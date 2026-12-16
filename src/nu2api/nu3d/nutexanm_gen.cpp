// nu2api/nu3d/nutexanm_gen.cpp: certain range 0x00711580..0x00712030.
// Texture-animation script compiler: tokens from a NuParse stream become
// 16-bit opcodes in a program block.

#include "../nucore/common.h"
#include <string.h>

// Not yet named (nupad_gen.cpp / numemblk_gen.cpp ranges).
extern "C" void *NuMemAllocUnk006e1d50(int size, const char *file, int line);
extern "C" int NuParseUnk006da8d0(struct NuParse *p);
extern "C" int NuParseIntUnk006dd060(struct NuParse *p);
extern "C" int NuStrCmpUnk006dc3a0(const char *a, const char *b);
extern "C" void NuStrCpyUnk006d7590(char *dst, const char *src);
// An empty inline function in TT.s build (0x006fceb0 is a lone `ret`): the
// compiler knows it clobbers nothing, so callers keep values in ecx across it.
static void NuErrorUnk006fceb0(...) {}

struct NuParse {
  unsigned char pad0[0x910];
  char *token;
  unsigned char pad1[0x91c - 0x914];
  int line;
};

struct NuTexAnmProg {
  int f0;
  int f4;
  char name[0x20];       // 0x08
  int onSignal[0x20];    // 0x28
  int offSignal[0x20];   // 0xa8
  unsigned int onMask;   // 0x128
  unsigned int offMask;  // 0x12c
  short labelName[0x20]; // 0x130
  short labelOp[0x20];
  int numLabels;
  short numOps;
  short pad1;
  unsigned short mask; // 0x1b8
  short ops[1];
};

struct NuTexAnm {
  int f0;
  int f4;
  unsigned char pad0[0x88 - 8];
  int f88;
  unsigned char pad1[0xcc - 0x8c];
  int fcc;
  int fd0;
  int fd4;
  int fd8;
  int fdc;
  int fe0;
  int fe4;
  int flags;
};

// GLOBAL: LEGOBATMAN 0x029f1888
NuTexAnmProg *g_texAnmProg;
// GLOBAL: LEGOBATMAN 0x029edc70
int g_texAnmNumNames;
// GLOBAL: LEGOBATMAN 0x029f2e50
char g_texAnmNames[0x40][0x15];
// GLOBAL: LEGOBATMAN 0x029e3adc
int g_texAnmNumVars;
// GLOBAL: LEGOBATMAN 0x029de428
char g_texAnmVars[0x100][0x15];
// GLOBAL: LEGOBATMAN 0x029e3b20
int g_texAnmNameOp[0x40];

// Line number of the allocation in TT's file is 564; it is an immediate.
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711580
NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4) {
  NuTexAnm *anm;
  if (heap != NULL) {
    *heap = (*heap + 3) & ~3u;
    anm = (NuTexAnm *)*heap;
    *heap += sizeof(NuTexAnm);
  } else {
    anm = (NuTexAnm *)NuMemAllocUnk006e1d50(sizeof(NuTexAnm), __FILE__, 564);
  }
  if (anm != NULL) {
    anm->f0 = p4;
    anm->f4 = 0;
    anm->f88 = 0;
    anm->fcc = 0;
    anm->fd0 = 0;
    anm->fd4 = 0;
    anm->fd8 = 0;
    anm->fdc = p2;
    anm->fe0 = p3;
    anm->fe4 = 0;
    if (heap != NULL) {
      anm->flags &= ~1u;
    } else {
      anm->flags |= 1;
    }
  }
  return anm;
}

// STUB: LEGOBATMAN 0x00711660
// does not compile yet: C2065: 'TEXANIM_CMP_EQ' : undeclared identifier
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
i32 TextureAnimationConditionPrivate(i32 condition, i32 texture, i32 value) {
    switch (condition) {
        case TEXANIM_CMP_EQ:
            if (texture == value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_LT:
            if (texture < value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_GT:
            if (texture > value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_LE:
            if (texture <= value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_GE:
            if (texture >= value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_NE:
            if (texture != value) {
                return 1;
            }
            break;
    }
    return 0;
}
#endif

// 0 '=', 1 '<', 2 '>', 3 '<=', 4 '>=', 5 '!=' or '<>'. Bytes match except the
// placement of the shared `return 5` block; not matched yet.
// STUB: LEGOBATMAN 0x007116d0
static int NuTexAnmParseCompareOp(NuParse *p) {
  char *t;
  NuParseUnk006da8d0(p);
  t = p->token;
  switch (t[0]) {
  case '<':
    switch (t[1]) {
    case '=':
      return 3;
    case '>':
      return 5;
    }
    return 1;
  case '>':
    return t[1] == '=' ? 4 : 2;
  case '!':
    return 5;
  case '=':
    return 0;
  default:
    NuErrorUnk006fceb0(t, p->line);
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00711770
int NuTexAnmFindOrAddName(char *name) {
  int i;
  if (strlen(name) >= 0x15)
    name[0x14] = 0;
  for (i = 0; i < g_texAnmNumNames; i++) {
    if (NuStrCmpUnk006dc3a0(g_texAnmNames[i], name) == 0)
      return i;
  }
  if (g_texAnmNumNames >= 0x40)
    NuErrorUnk006fceb0();
  NuStrCpyUnk006d7590(g_texAnmNames[g_texAnmNumNames++], name);
  return g_texAnmNumNames - 1;
}

// FUNCTION: LEGOBATMAN 0x00711800
int NuTexAnmFindOrAddVar(char *name) {
  int i;
  if (strlen(name) >= 0x15)
    name[0x14] = 0;
  for (i = 0; i < g_texAnmNumVars; i++) {
    if (NuStrCmpUnk006dc3a0(g_texAnmVars[i], name) == 0)
      return i;
  }
  if (g_texAnmNumVars >= 0x100)
    NuErrorUnk006fceb0();
  NuStrCpyUnk006d7590(g_texAnmVars[g_texAnmNumVars++], name);
  return g_texAnmNumVars - 1;
}

// FUNCTION: LEGOBATMAN 0x00711890
void pftaScriptMask(NuParse *p) {
  g_texAnmProg->mask = (unsigned short)NuParseIntUnk006dd060(p);
}

// FUNCTION: LEGOBATMAN 0x007118b0
void pftaTex(NuParse *p) {
  int a = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0;
  prog->ops[prog->numOps++] = (short)a;
}

// FUNCTION: LEGOBATMAN 0x00711900
void pftaTexR(NuParse *p) {
  int a = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 1;
  prog->ops[prog->numOps++] = (short)a;
}

// FUNCTION: LEGOBATMAN 0x00711950
void pftaTexAdj(NuParse *p) {
  int a = NuParseIntUnk006dd060(p);
  int b = NuParseIntUnk006dd060(p);
  int c = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 2;
  prog->ops[prog->numOps++] = (short)a;
  prog->ops[prog->numOps++] = (short)b;
  prog->ops[prog->numOps++] = (short)c;
}

// FUNCTION: LEGOBATMAN 0x007119f0
void pftaTexAdjR(NuParse *p) {
  int a = NuParseIntUnk006dd060(p);
  int b = NuParseIntUnk006dd060(p);
  int c = NuParseIntUnk006dd060(p);
  int d = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 3;
  prog->ops[prog->numOps++] = (short)a;
  prog->ops[prog->numOps++] = (short)b;
  prog->ops[prog->numOps++] = (short)c;
  prog->ops[prog->numOps++] = (short)d;
}

// FUNCTION: LEGOBATMAN 0x00711ab0
void pftaWait(NuParse *p) {
  int a = NuParseIntUnk006dd060(p);
  int b = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 4;
  prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
  prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOBATMAN 0x00711b50
void pftaRate(NuParse *p) {
  int a = NuParseIntUnk006dd060(p);
  int b = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 7;
  prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
  prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOBATMAN 0x00711bf0
void pftaOn(NuParse *p) {
  int signal = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->onSignal[signal] = prog->numOps;
  prog->onMask |= 1 << signal;
}

// FUNCTION: LEGOBATMAN 0x00711c20
void pftaOff(NuParse *p) {
  int signal = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->offSignal[signal] = prog->numOps;
  prog->offMask |= 1 << signal;
}

// FUNCTION: LEGOBATMAN 0x00711c60
void pftaLabel(NuParse *p) {
  int name;
  NuParseUnk006da8d0(p);
  name = NuTexAnmFindOrAddName(p->token);
  g_texAnmNameOp[name] = g_texAnmProg->numOps;
}

// FUNCTION: LEGOBATMAN 0x00711c90
void pftaXDef(NuParse *p) {
  int var;
  NuTexAnmProg *prog;
  NuParseUnk006da8d0(p);
  var = NuTexAnmFindOrAddVar(p->token);
  prog = g_texAnmProg;
  prog->labelName[prog->numLabels] = (short)var;
  prog->labelOp[prog->numLabels] = prog->numOps;
  prog->numLabels++;
}

// FUNCTION: LEGOBATMAN 0x00711ce0
void pftaGoto(NuParse *p) {
  int name;
  NuTexAnmProg *prog;
  NuParseUnk006da8d0(p);
  name = NuTexAnmFindOrAddName(p->token);
  prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 9;
  prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711d40
void pftaXRef(NuParse *p) {
  int var;
  NuTexAnmProg *prog;
  NuParseUnk006da8d0(p);
  var = NuTexAnmFindOrAddVar(p->token);
  prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0x11;
  prog->ops[prog->numOps++] = (short)var;
}

// FUNCTION: LEGOBATMAN 0x00711da0
void pftaBtex(NuParse *p) {
  int op = NuTexAnmParseCompareOp(p);
  int value = NuParseIntUnk006dd060(p);
  int name;
  NuParseUnk006da8d0(p);
  name = NuTexAnmFindOrAddName(p->token);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xb;
  prog->ops[prog->numOps++] = (short)op;
  prog->ops[prog->numOps++] = (short)value;
  prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711e40
void pftaGosub(NuParse *p) {
  int name;
  NuTexAnmProg *prog;
  NuParseUnk006da8d0(p);
  name = NuTexAnmFindOrAddName(p->token);
  prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xa;
  prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711ea0
void pftaRet(NuParse *p) {
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xc;
}

// FUNCTION: LEGOBATMAN 0x00711ec0
void pftaRepeat(NuParse *p) {
  int count = NuParseIntUnk006dd060(p);
  if (count == 0)
    count = 0x7fffffff;
  int b = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xd;
  prog->ops[prog->numOps++] = (short)count;
  prog->ops[prog->numOps++] = (short)b;
}

// FUNCTION: LEGOBATMAN 0x00711f40
void pftaRepend(NuParse *p) {
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xe;
}

// FUNCTION: LEGOBATMAN 0x00711f60
void pftaUntiltex(NuParse *p) {
  int op = NuTexAnmParseCompareOp(p);
  int value = NuParseIntUnk006dd060(p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xf;
  prog->ops[prog->numOps++] = (short)op;
  prog->ops[prog->numOps++] = (short)value;
}

// FUNCTION: LEGOBATMAN 0x00711fd0
void pftaEnd(NuParse *p) {
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0x10;
}

// FUNCTION: LEGOBATMAN 0x00711ff0
void pftaScriptname(NuParse *p) {
  char *dst;
  NuParseUnk006da8d0(p);
  dst = g_texAnmProg->name;
  p->token[0x20] = 0;
  strcpy(dst, p->token);
}

// Not yet named (nufpar / numemblk ranges); saga names in comments.
extern "C" NuParse *NuParseOpenUnk006dfab0(int file);           // NuFParOpen
extern "C" void NuParsePushComUnk006d3ec0(NuParse *p, void *t); // NuFParPushCom
extern "C" int NuParseLineUnk006df910(NuParse *p);              // NuFParGetLine
extern "C" int NuParseInterpretUnk006dd2d0(NuParse *p); // NuFParInterpretWord
extern "C" void NuParseCloseUnk006d40c0(NuParse *p);    // NuFParClose
void NuTexAnmProgInitUnk007112b0(NuTexAnmProg *prog);
void NuTexAnmProgEndUnk00711480(NuTexAnmProg *prog);

// GLOBAL: LEGOBATMAN 0x009a6de0
extern unsigned char g_texAnmComTab[];
// GLOBAL: LEGOBATMAN 0x029f3f48
extern NuTexAnmProg *g_texAnmProgs;

// STUB: LEGOBATMAN 0x00712030
// close: orig keeps `end` in its stack slot and caches 0 in ebx (buffer only
// in eax); ours enregisters end. An inline helper taking &end fixes that but
// then the empty-error call disappears.
NuTexAnmProg *NuTexAnimProgParseFile(int file, VARIPTR *buffer, VARIPTR end,
                                     int p4) {
  NuTexAnmProg *prog;
  NuParse *p;
  int len = 0;

  if (buffer != 0) {
    prog = (NuTexAnmProg *)((buffer->addr + 3) & ~3);
  } else {
    prog = (NuTexAnmProg *)NuMemAllocUnk006e1d50(0x400, __FILE__, 0x3d2);
    end.addr = (unsigned int)prog + 0x3ff;
  }
  g_texAnmNumNames = 0;
  memset(g_texAnmNames, 0, sizeof(g_texAnmNames));
  p = NuParseOpenUnk006dfab0(file);
  if (p == 0)
    return (NuTexAnmProg *)len;
  NuParsePushComUnk006d3ec0(p, g_texAnmComTab);
  if ((unsigned int)(prog + 1) >= end.addr)
    NuErrorUnk006fceb0();
  NuTexAnmProgInitUnk007112b0(prog);
  g_texAnmProg = prog;
  while (NuParseLineUnk006df910(p) != 0) {
    len = NuParseUnk006da8d0(p);
    if (len != 0 && NuParseInterpretUnk006dd2d0(p) == 0 &&
        p->token[0] != '\0' && p->token[len - 1] == ':') {
      p->token[len - 1] = '\0';
      int name = NuTexAnmFindOrAddName(p->token);
      g_texAnmNameOp[name] = g_texAnmProg->numOps;
    }
    if ((unsigned int)&prog->ops[prog->numOps] >= end.addr)
      NuErrorUnk006fceb0();
  }
  if (buffer != 0)
    buffer->addr = (unsigned int)&prog->ops[prog->numOps];
  NuParseCloseUnk006d40c0(p);
  NuTexAnmProgEndUnk00711480(prog);
  prog->f0 = (int)g_texAnmProgs;
  if (g_texAnmProgs != 0)
    g_texAnmProgs->f4 = (int)prog;
  prog->f4 = 0;
  g_texAnmProgs = prog;
  return prog;
}

void RndrStateSetReflection(i32 reflection);

// GLOBAL: LEGOBATMAN 0x029f3f20
extern i32 g_nuRndrUnk029f3f20;

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
typedef struct PC_TEXTURE_ANIM_ENV { // size 0xec
  void *program;                     // 0x00
  i32 instruction_index;             // 0x04
  i32 loop_counts[16];               // 0x08
  i32 loop_starts[16];               // 0x48
  i32 loop_depth;                    // 0x88
  i32 return_stack[16];              // 0x8c
  i32 call_depth;                    // 0xcc
  i32 wait_base;                     // 0xd0
  i32 wait_random;                   // 0xd4
  i32 wait_remaining;                // 0xd8
  struct numtl_s *material;          // 0xdc
  u16 *texture_ids;                  // 0xe0
  i32 texture_index;                 // 0xe4
  u32 flags;                         // 0xe8
} PC_TEXTURE_ANIM_ENV;

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIMATION {          // size 0x20
  TEXTURE_ANIMATION *next;          // 0x00
  TEXTURE_ANIMATION *previous;      // 0x04
  u16 *texture_ids;                 // 0x08
  i16 texture_count;                // 0x0c
  u8 flags;                         // 0x0e
  u8 reserved_0f;                   // 0x0f
  struct numtl_s *material;         // 0x10
  PC_TEXTURE_ANIM_ENV *environment; // 0x14
  char *name;                       // 0x18
  char *program_name;               // 0x1c
};

static u32 nta_sig_off = 0;

static u32 nta_sig_on = 0;

static u32 nta_sig_old = 0;

extern int NuFileOpen(char *path, int mode);
extern void NuFileClose(int file);

// FUNCTION: LEGOBATMAN 0x007121a0
NuTexAnmProg *NuTexAnimProgReadScript(char *path, VARIPTR *buffer, VARIPTR end,
                                      i32 fps) {
  NuTexAnmProg *program = 0;
  int file = NuFileOpen(path, 0);
  if (file != 0) {
    program = NuTexAnimProgParseFile(file, buffer, end, fps);
    NuFileClose(file);
  }
  return program;
}

struct TexAnmDataB712620 {
  char pad0[0x130];
  i16 ids[0x20];
  i16 vals[0x20];
  i32 count;
};

struct TexAnmObj712620 {
  TexAnmDataB712620 *data;
  i32 f4;
  char pad8[0x80];
  i32 f88;
  char pad8c[0x40];
  i32 fcc;
  char padd0[8];
  i32 fd8;
};

struct TexAnmNode712620 {
  TexAnmNode712620 *next;
  char pad4[0x10];
  TexAnmObj712620 *obj;
};

struct TexAnmList712620 {
  TexAnmNode712620 *head;
  TexAnmList712620 *next;
};

extern TexAnmList712620 *g_texanm_list_029f3f4c;

// FUNCTION: LEGOBATMAN 0x00712620
void TexAnmResetByID_712620(i32 id, TexAnmObj712620 *skip) {
  for (TexAnmList712620 *l = g_texanm_list_029f3f4c; l; l = l->next) {
    for (TexAnmNode712620 *n = l->head; n; n = n->next) {
      TexAnmObj712620 *o = n->obj;
      if (o && o != skip) {
        TexAnmDataB712620 *d = o->data;
        if (d && d->count > 0) {
          for (i32 i = 0; i < d->count; i++) {
            if (d->ids[i] == id) {
              o->f4 = d->vals[i];
              o->fd8 = 0;
              o->fcc = 0;
              o->f88 = 0;
              break;
            }
          }
        }
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712c70
void NuTexAnimSetSignals(u32 signals) {
  u32 changed = nta_sig_old ^ signals;
  nta_sig_on = changed & signals;
  nta_sig_off = changed & ~signals;
  nta_sig_old = signals;
}

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712ca0
void NuTexAnimProcessList(TEXTURE_ANIMATION *animation) {
  while (animation != NULL) {
    if (animation->environment != NULL) {
      NuTexAnimEnvProc(animation->environment);
    }
    animation = animation->next;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712cd0
void NuTexAnimResetList(TEXTURE_ANIMATION *animation) {
  while (animation != NULL) {
    PC_TEXTURE_ANIM_ENV *environment = animation->environment;
    if (environment != NULL) {
      environment->instruction_index = 0;
      environment->loop_depth = 0;
      environment->call_depth = 0;
      environment->wait_base = 0;
      environment->wait_random = 0;
      environment->wait_remaining = 0;
      environment->texture_index = 0;
    }
    animation = animation->next;
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
typedef struct PC_TEXTURE_ANIM_LIST {    // size 0xc
  void *first;                           // 0x0
  struct PC_TEXTURE_ANIM_LIST *next;     // 0x4
  struct PC_TEXTURE_ANIM_LIST *previous; // 0x8
} PC_TEXTURE_ANIM_LIST;

void NuThreadCriticalSectionEnd(i32 cs);

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);

extern PC_TEXTURE_ANIM_LIST *ntal_first;

extern u16 script_mask;

static u16 nta_script_mask = 0;

static i32 nta_iframetime = 0;

void NuThreadCriticalSectionBegin(i32 cs);

static i32 nutexanm_critical_section = -1;

extern u16 g_unk009a6dd8;

struct NuTexAnmNode {
  i32 key;
  NuTexAnmNode *next;
  NuTexAnmNode *prev;
};
extern NuTexAnmNode *g_nta_list;
extern NuTexAnmNode *g_nta_free;
// FUNCTION: LEGOBATMAN 0x00712d80
void FUN_00712d80(i32 key) {
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  NuTexAnmNode *n = g_nta_list;
  while (n != 0) {
    if (n->key == key) {
      if (n->next != 0) {
        n->next->prev = n->prev;
      }
      if (n->prev != 0) {
        n->prev->next = n->next;
      } else {
        g_nta_list = n->next;
      }
      n->next = g_nta_free;
      g_nta_free = n;
      NuThreadCriticalSectionEnd(nutexanm_critical_section);
      return;
    }
    n = n->next;
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// FUNCTION: LEGOBATMAN 0x00712e00
void SetUnk009a6dd8(u16 v) { g_unk009a6dd8 = v; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712e10
void NuTexAnimProcess(f32 frame_time) {
  PC_TEXTURE_ANIM_LIST *list;
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  nta_iframetime = (i32)(frame_time * 4096.0);
  nta_script_mask = script_mask;
  for (list = ntal_first; list != NULL; list = list->next) {
    TEXTURE_ANIMATION *animation = (TEXTURE_ANIMATION *)list->first;
    while (animation != NULL) {
      if (animation->environment != NULL) {
        NuTexAnimEnvProc(animation->environment);
      }
      animation = animation->next;
    }
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

#include "nuspecial.h"

#include "../numath/nuvec.h"

#include "../numath/numtx.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_KEY { // size 0x10
  f32 time;                        // 0x0
  f32 reciprocal_span;             // 0x4
  f32 tangent;                     // 0x8
  f32 value;                       // 0xc
} NUANIM_LEGACY_KEY;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CURVE { // size 0x10
  u8 key_mask[4];                    // 0x0
  NUANIM_LEGACY_KEY *keys;           // 0x4
  i32 key_count;                     // 0x8
  u32 flags;                         // 0xc
} NUANIM_LEGACY_CURVE;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_SET { // size 0x10
  u32 flags;                       // 0x0
  f32 *constants;                  // 0x4
  NUANIM_LEGACY_CURVE **curves;    // 0x8
  i8 curve_count;                  // 0xc
  u8 unknown_0d[3];                // 0xd
} NUANIM_LEGACY_SET;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CHUNK { // size 0xc
  i32 node_count;                    // 0x0
  u32 unknown_04;                    // 0x4
  NUANIM_LEGACY_SET **curve_sets;    // 0x8
} NUANIM_LEGACY_CHUNK;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_TIME2 { // size 0x18
  f32 time;                   // 0x00
  f32 time_offset;            // 0x04
  i32 chunk;                  // 0x08
  u32 time_mask;              // 0x0c
  u32 time_byte;              // 0x10
  i32 chunk_frame;            // 0x14
} NUANIM_TIME2;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_JOINT_OVERRIDE { // size 0x34
  NUVEC rotation;                       // 0x00
  NUVEC translation;                    // 0x0c
  NUVEC scale;                          // 0x18
  i16 rotation_max[3];                  // 0x24
  i16 rotation_min[3];                  // 0x2a
  u8 joint_index;                       // 0x30
  u8 flags;                             // 0x31
  u8 unknown_32[2];                     // 0x32
} NUHGOBJ_JOINT_OVERRIDE;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_RENDER_PART { // size 0x14
  const char *name;                  // 0x00
  nuhspecial_s **rigid;              // 0x04
  nuhspecial_s *smooth;              // 0x08
  nuhspecial_s **alternate_rigid;    // 0x0c
  nuhspecial_s *alternate_smooth;    // 0x10
} NUHGOBJ_RENDER_PART;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_POI { // size 0x50
  NUMTX matrix;              // 0x00
  u8 unknown_40[4];          // 0x40
  u8 joint_index;            // 0x44
  u8 unknown_45[11];         // 0x45
} NUHGOBJ_POI;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_EVAL_JOINT { // size 0x60
  NUMTX bind_matrix;                // 0x00
  NUVEC pivot;                      // 0x40
  u8 unknown_4c_4f[4];              // 0x4c
  u8 parent_index;                  // 0x50
  u8 flags;                         // 0x51
  u8 unknown_52_5f[14];             // 0x52
} NUHGOBJ_EVAL_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_TEXTURE_ANIM { // size 0x20
  char *name;                         // 0x00
  u32 unknown_04;                     // 0x04
  i16 *frames;                        // 0x08
  i16 frame_count;                    // 0x0c
  i16 unknown_0e;                     // 0x0e
  struct numtl_s *material;           // 0x10
  u8 unknown_14[12];                  // 0x14
} NUHGOBJ_TEXTURE_ANIM;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {  // size 0x10
  f32 duration;                        // 0x0
  u32 unknown_04;                      // 0x4
  i32 chunk_count;                     // 0x8
  struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_EVAL {               // size 0x1c4
  u8 unknown_0[0xc];                        // 0x000
  struct numtl_s **materials;               // 0x00c
  i32 material_count;                       // 0x010
  u8 unknown_14[0x4c];                      // 0x014
  i32 texture_count;                        // 0x060
  NUHGOBJ_TEXTURE_ANIM *textures;           // 0x064
  u8 unknown_68[0xa8];                      // 0x068
  struct nudisplay_list_s *display_list;    // 0x110
  u8 data_0x114[84];                        // 0x114
  i32 joint_count;                          // 0x168
  NUHGOBJ_EVAL_JOINT *joints;               // 0x16c
  NUMTX *bind_matrices;                     // 0x170
  NUMTX *inverse_bind;                      // 0x174
  i32 joint_override_map_count;             // 0x178
  u8 *joint_override_map;                   // 0x17c
  u8 data_0x180[4];                         // 0x180
  NUHGOBJ_POI *points;                      // 0x184
  i32 point_index_count;                    // 0x188
  u8 *point_index_map;                      // 0x18c
  i32 render_count;                         // 0x190
  NUHGOBJ_RENDER_PART *render_parts;        // 0x194
  u8 unknown_198[4];                        // 0x198
  struct PC_HG_SHADOW_GROUP *shadow_groups; // 0x19c
  u8 suppress_shadow_points;                // 0x1a0
  u8 unknown_1a1[11];                       // 0x1a1
  NUVEC bounds_min;                         // 0x1ac
  NUVEC bounds_max;                         // 0x1b8
} NUHGOBJ_EVAL;

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *, NUANIM_TIME2 *,
                                      NUANIM_LEGACY_SET *, NUANIM_TIME2 *, f32,
                                      NUHGOBJ_EVAL_JOINT *, NUVEC *, NUVEC *,
                                      NUMTX *, NUHGOBJ_JOINT_OVERRIDE *);

void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame,
                        NUANIM_TIME2 *time);

extern i32 ddmaxjoints;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712e90
void NuTexAnimRestart(void) {
  PC_TEXTURE_ANIM_LIST *list;
  for (list = ntal_first; list != NULL; list = list->next) {
    NuTexAnimResetList((TEXTURE_ANIMATION *)list->first);
  }
}

int NuStrICmp(const char *a, const char *b);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712ec0
TEXTURE_ANIMATION *NuTexAnimFind(TEXTURE_ANIMATION *animation,
                                 const char *name) {
  while (animation != NULL) {
    if (NuStrICmp(animation->name, name) == 0) {
      return animation;
    }
    animation = animation->next;
  }
  return NULL;
}

struct DwaTime {
  i32 a, b, c, d, e, f;
};
struct DwaAnim {
  char pad0[6];
  i16 curve_count;
  char pad1[4];
  char *curves;
  char *types;
};
extern void FUN_0070b060(DwaAnim *anim, f32 frame, DwaTime *t);
extern f32 FUN_0070a8b0(void *cell, DwaTime *t, i32 type);
extern void *NuRndrAllocDWABlock(i32 count);
extern void **NuRndrCreateBlendShapeDWAPointers(i32 count);
extern int NuAnimNumNodes(void *animation);

// STUB: LEGOBATMAN 0x007133c0
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, DwaAnim *animation,
                           f32 frame) {
  DwaTime time;
  f32 *cells = NULL;
  char *types = NULL;
  i32 render;
  void **result = NULL;
  if (animation != NULL && count != 0) {
    FUN_0070b060(animation, frame, &time);
    if (indices == NULL) {
      count = 1;
    }
    result = NuRndrCreateBlendShapeDWAPointers(count);
    if (result != NULL) {
      memset(result, 0, ((u32)count * 4 + 15u) >> 4);
      for (render = 0; render < count; ++render) {
        i32 node;
        i32 curves;
        i32 curve;
        f32 *weights;
        if (indices != NULL) {
          node = indices[render];
          if (node < 0) {
            continue;
          }
          if (node >= NuAnimNumNodes(animation)) {
            result[render] = NuRndrAllocDWABlock(0);
            continue;
          }
        } else {
          node = 0;
        }
        curves = animation->curve_count;
        weights = (f32 *)NuRndrAllocDWABlock(curves);
        result[render] = weights;
        cells = (f32 *)animation->curves + curves * node;
        types = &animation->types[curves * node];
        if (weights != NULL) {
          for (curve = 0; curve < curves; ++curve) {
            f32 value;
            if (types[curve] == 0) {
              value = cells[curve];
            } else {
              value = FUN_0070a8b0(&cells[curve], &time, types[curve]);
            }
            weights[2 + curve] = value;
          }
        }
      }
    }
  }
  return result;
}

// STUB: LEGOBATMAN 0x00713520
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, DwaAnim *animation_a,
                            f32 frame_a, DwaAnim *animation_b, f32 frame_b,
                            f32 blend) {
  DwaTime time_a;
  DwaTime time_b;
  void **result = NULL;
  f32 *cells_a = NULL;
  f32 *cells_b = NULL;
  char *types_a = NULL;
  char *types_b = NULL;
  i32 render;
  if ((animation_a != NULL || animation_b != NULL) && count != 0) {
    if (animation_a != NULL) {
      FUN_0070b060(animation_a, frame_a, &time_a);
    }
    if (animation_b != NULL) {
      FUN_0070b060(animation_b, frame_b, &time_b);
    }
    if (indices == NULL) {
      count = 1;
    }
    result = NuRndrCreateBlendShapeDWAPointers(count);
    memset(result, 0, ((u32)count * 4 + 15u) >> 4);
    if (result != NULL) {
      for (render = 0; render < count; ++render) {
        i32 node;
        i32 count_a;
        i32 count_b;
        i32 curves;
        i32 curve;
        f32 *weights;
        if (indices != NULL) {
          node = indices[render];
          if (node < 0) {
            continue;
          }
        } else {
          node = 0;
        }
        if (animation_a != NULL && node < NuAnimNumNodes(animation_a)) {
          count_a = animation_a->curve_count;
          cells_a = (f32 *)animation_a->curves + count_a * node;
          types_a = &animation_a->types[count_a * node];
        } else {
          count_a = 0;
        }
        if (animation_b != NULL && node < NuAnimNumNodes(animation_b)) {
          count_b = animation_b->curve_count;
          cells_b = (f32 *)animation_b->curves + count_b * node;
          types_b = &animation_b->types[count_b * node];
        } else {
          count_b = 0;
        }
        curves = count_a > count_b ? count_a : count_b;
        weights = (f32 *)NuRndrAllocDWABlock(curves);
        result[render] = weights;
        if (weights == NULL) {
          continue;
        }
        for (curve = 0; curve < curves; ++curve) {
          f32 value_a;
          f32 value_b;
          if (curve < count_a) {
            value_a =
                types_a[curve] == 0
                    ? cells_a[curve]
                    : FUN_0070a8b0(&cells_a[curve], &time_a, types_a[curve]);
          } else {
            value_a = 0.0f;
          }
          if (curve < count_b) {
            value_b =
                types_b[curve] == 0
                    ? cells_b[curve]
                    : FUN_0070a8b0(&cells_b[curve], &time_b, types_b[curve]);
          } else {
            value_b = 0.0f;
          }
          weights[2 + curve] = value_b * blend + value_a * (1.0f - blend);
        }
      }
    }
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007137c0
void NuHGobjEvalAnimBlend(NUHGOBJ_EVAL *object,
                          NUANIM_LEGACY_HEADER *animation_a, f32 frame_a,
                          NUANIM_LEGACY_HEADER *animation_b, f32 frame_b,
                          f32 blend, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices) {
  NUVEC scales[256];
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
  NUMTX local_matrix;
  NUANIM_TIME2 time_a;
  NUANIM_TIME2 time_b;
  NUANIM_LEGACY_CHUNK *chunk_a;
  NUANIM_LEGACY_CHUNK *chunk_b;
  u8 index;
  if (object->joint_count > ddmaxjoints) {
    ddmaxjoints = object->joint_count;
  }
  scales[255].x = 1.0f;
  scales[255].y = 1.0f;
  scales[255].z = 1.0f;
  NuAnimDataCalcTime(animation_a, frame_a, &time_a);
  chunk_a = animation_a->chunks[time_a.chunk];
  NuAnimDataCalcTime(animation_b, frame_b, &time_b);
  chunk_b = animation_b->chunks[time_b.chunk];
  if (override_count != 0) {
    memset(joint_overrides, 0,
           object->joint_count * sizeof(joint_overrides[0]));
    for (index = 0; index < override_count; ++index) {
      u8 override_index = overrides[index].joint_index;
      if (override_index < object->joint_override_map_count) {
        u8 joint_index = object->joint_override_map[override_index];
        if (joint_index != 0xff) {
          joint_overrides[joint_index] = &overrides[index];
        }
      }
    }
  }
  for (index = 0; index < object->joint_count; ++index) {
    NUMTX *output = &matrices[index];
    NUHGOBJ_JOINT_OVERRIDE *joint_override =
        override_count != 0 ? joint_overrides[index] : NULL;
    NUMTX *local;
    if (chunk_a->curve_sets[index] != NULL &&
        chunk_b->curve_sets[index] != NULL) {
      NuAnimCurveSetApplyBlendToJoint2(
          chunk_a->curve_sets[index], &time_a, chunk_b->curve_sets[index],
          &time_b, blend, &object->joints[index], &scales[index],
          &scales[object->joints[index].parent_index], &local_matrix,
          joint_override);
      local = &local_matrix;
    } else {
      local = &object->bind_matrices[index];
    }
    if (object->joints[index].parent_index == 0xff) {
      *output = *local;
    } else {
      NuMtxMulVU0(output, local, &matrices[object->joints[index].parent_index]);
    }
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nucamera.h
typedef struct nucamera_s { // size 0x78
  NUMTX mtx;                // 0x00
  f32 fov;                  // 0x40
  f32 aspect;               // 0x44
  f32 near_clip;            // 0x48
  f32 far_clip;             // 0x4c
  f32 projection_offset_x;  // 0x50
  f32 projection_offset_y;  // 0x54
  f32 projection_scale_x;   // 0x58
  f32 projection_scale_y;   // 0x5c
  f32 near_clip_override;   // 0x60
  f32 far_clip_override;    // 0x64
  f32 portal_nearclip;      // 0x68
  NUVEC scale;              // 0x6c
} NUCAMERA;

extern NUVEC NuRndrDebRangeInv;

extern NUVEC NuRndrDebRange;

extern NUVEC NuRndrDebBase;

extern NUVEC debris_box_corners[8];

extern NUCAMERA global_camera;

extern NUMTX debris_box_camera_cache;

extern i32 NuRndrStopUpdate;

extern i32 g_nuTexAnmUnk009a6ea4;

// FUNCTION: LEGOBATMAN 0x007139f0
void SetUnk009a6ea4(i32 v) { g_nuTexAnmUnk009a6ea4 = v; }

// FUNCTION: LEGOBATMAN 0x00713a00
i32 NuTexAnm_GetUnk009a6ea4(void) { return g_nuTexAnmUnk009a6ea4; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00713ac0
void NuRndrSetDebrisRange(NUVEC *base, NUVEC *range) {
  NuRndrDebBase = *base;
  NuRndrDebRange = *range;
  NuRndrDebRangeInv.x = 1.0f / NuRndrDebRange.x;
  NuRndrDebRangeInv.y = 1.0f / NuRndrDebRange.y;
  NuRndrDebRangeInv.z = 1.0f / NuRndrDebRange.z;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00713b30
void NuRndrSetDebBox(NUVEC *range) {
  NUVEC size;
  NUVEC corners[8];
  NUVEC minimum;
  NUVEC maximum;
  NUVEC base;
  i32 i;
  if (NuRndrStopUpdate == 0) {
    debris_box_camera_cache = global_camera.mtx;
  }
  size = *range;
  minimum.x = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m00) +
                      debris_box_camera_cache.m30) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m10)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m20));
  maximum.x = minimum.x;
  minimum.y = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m01) +
                      debris_box_camera_cache.m31) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m11)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m21));
  maximum.y = minimum.y;
  minimum.z = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m02) +
                      debris_box_camera_cache.m32) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m12)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m22));
  maximum.z = minimum.z;
  for (i = 1; i < 8; ++i) {
    corners[i].x = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m00) +
                           debris_box_camera_cache.m30) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m10)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m20));
    corners[i].y = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m01) +
                           debris_box_camera_cache.m31) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m11)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m21));
    corners[i].z = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m02) +
                           debris_box_camera_cache.m32) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m12)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m22));
    if (corners[i].x < minimum.x) {
      minimum.x = corners[i].x;
    }
    if (corners[i].y < minimum.y) {
      minimum.y = corners[i].y;
    }
    if (corners[i].z < minimum.z) {
      minimum.z = corners[i].z;
    }
    if (corners[i].x > maximum.x) {
      maximum.x = corners[i].x;
    }
    if (corners[i].y > maximum.y) {
      maximum.y = corners[i].y;
    }
    if (corners[i].z > maximum.z) {
      maximum.z = corners[i].z;
    }
  }
  base.x = (f32)((maximum.x + minimum.x) * 0.5 - size.x * 0.5);
  base.y = (f32)((maximum.y + minimum.y) * 0.5 - size.y * 0.5);
  base.z = (f32)((maximum.z + minimum.z) * 0.5 - size.z * 0.5);
  NuRndrDebBase = base;
  NuRndrDebRange = size;
  NuRndrDebRangeInv.x = 1.0f / size.x;
  NuRndrDebRangeInv.y = 1.0f / size.y;
  NuRndrDebRangeInv.z = 1.0f / size.z;
}

// GLOBAL: LEGOBATMAN 0x029f3f90
extern i32 g_nuRndrUnk029f3f90;

// FUNCTION: LEGOBATMAN 0x00713e40
extern "C" void NuRndrStartReflectionRender(i32 value) {
  g_nuRndrUnk029f3f90 = value;
  g_nuRndrUnk029f3f20 = 1;
  RndrStateSetReflection(1);
}

// name is a Mac pairing hint (gapfill): verify
// from saga nu2api/nu3d/nurndr_plain.cpp
// FUNCTION: LEGOBATMAN 0x00713e60
extern "C" void NuRndrEndReflectionRender(void) {
  g_nuRndrUnk029f3f20 = 0;
  RndrStateSetReflection(0);
}

extern f32 NuTrigTable[32768];

extern u32 PCWindFrameCount;

float NuRandFloatSeeded(unsigned int *seed);

extern f32 global_windspeed;

extern f32 global_windscale;

static void WindShearComponentsPC(f32 *shear_x, f32 *shear_z, i32 wind_scale,
                                  i32 wind_speed) {
  f32 amplitude = (f32)(((f64)wind_scale / 65535.0) * global_windscale);
  f32 speed = (f32)(((f64)wind_speed / 65535.0) * global_windspeed);
  u32 seed = (u32)wind_speed;
  f32 random_phase = NuRandFloatSeeded(&seed) * 3.142f * 2.0;
  f32 phase = (f32)PCWindFrameCount * speed + random_phase;
  f32 cos_half = (f32)(NuTrigTable[((0x4000 - (i32)(((f32)(phase * (f64)2.3f)) *
                                                    -10430.3779296875)) >>
                                    1) &
                                   0x7fff] *
                       0.5);
  f32 cos_quarter =
      (f32)(NuTrigTable[((0x4000 - (i32)(((f32)(phase * (f64)4.4f)) *
                                         -10430.3779296875)) >>
                         1) &
                        0x7fff] *
            0.25);
  f64 sin_sum =
      (f32)(NuTrigTable[((i32)(((f32)(phase * (f64)2.1f)) * 10430.3779296875) >>
                         1) &
                        0x7fff] *
            0.5) +
      NuTrigTable[((i32)(phase * 10430.3779296875) >> 1) & 0x7fff];
  *shear_x = (f32)((sin_sum +
                    (f32)(0.25 * NuTrigTable[((i32)(((f32)(phase * (f64)4.2f)) *
                                                    10430.3779296875) >>
                                              1) &
                                             0x7fff])) *
                   amplitude);
  *shear_z =
      (f32)(((f64)NuTrigTable[((0x4000 - (i32)(((f32)(phase * (f64)1.1f)) *
                                               -10430.3779296875)) >>
                               1) &
                              0x7fff] +
             cos_half + cos_quarter) *
            amplitude);
}

struct Blk8 {
  i32 v[8];
};
extern Blk8 g_unk029f1920;
extern i32 g_unk029f2b18;
extern i32 g_rndr_state_global_id;
extern i16 g_unk00b102e8;
extern i32 g_unk00b10560;

// FUNCTION: LEGOBATMAN 0x00713ed0
i32 SetRndrBlock(Blk8 *src, i32 value) {
  g_unk029f1920 = *src;
  g_unk029f2b18 = value;
  g_rndr_state_global_id += 1;
  g_unk00b102e8 += 1;
  g_unk00b10560 = 0;
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714110
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed) {
  f32 shear_x;
  f32 shear_z;
  WindShearComponentsPC(&shear_x, &shear_z, wind_scale, wind_speed);
  *output = *input;
  output->m10 = input->m00 * shear_x + input->m10 + input->m20 * shear_z;
  output->m11 = input->m01 * shear_x + input->m11 + input->m21 * shear_z;
  output->m12 = input->m02 * shear_x + input->m12 + input->m22 * shear_z;
  output->m13 = shear_x * input->m03 + input->m13 + shear_z * input->m23;
}

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);

i32 NuAtan2D(f32 dx, f32 dy);

extern i32 g_unk029f3f84;

// FUNCTION: LEGOBATMAN 0x007141b0
void SetUnk029f3f84(i32 v) { g_unk029f3f84 = v; }

i32 qrand(void);
extern "C" f32 NuFsqrt(f32 f);
extern "C" void NuVec4MtxTransformVU0(void *out, void *in, void *m);

struct Unk7142e0Mtx {
  f32 t[3];
  f32 r[3][3];
};

// FUNCTION: LEGOBATMAN 0x007141c0
void FUN_007141c0(f32 *out, void *vu0m, Unk7142e0Mtx *m) {
  f32 v[3];
  f32 len;
  f32 inv;
  v[0] = (f32)(qrand() - 32768.0);
  v[1] = (f32)(qrand() - 32768.0);
  v[2] = (f32)(qrand() - 32768.0);
  len = v[1] * v[1] + v[0] * v[0] + v[2] * v[2];
  inv = 1.0f / NuFsqrt(len);
  v[0] *= inv;
  v[1] *= inv;
  v[2] *= inv;
  out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
  out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
  out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
  out[3] = 1.0f;
  NuVec4MtxTransformVU0(out, out, vu0m);
}

// FUNCTION: LEGOBATMAN 0x007142e0
void FUN_007142e0(f32 *out, void *vu0m, Unk7142e0Mtx *m) {
  f32 v[3];
  f32 len;
  f32 inv;
  v[0] = (f32)((qrand() - 0x8000) * 3.0517578125e-05);
  v[1] = (f32)(qrand() - 32768.0);
  v[2] = (f32)(qrand() - 32768.0);
  len = v[1] * v[1] + v[2] * v[2];
  inv = 1.0f / NuFsqrt(len);
  v[1] *= inv;
  v[2] *= inv;
  out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
  out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
  out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
  out[3] = 1.0f;
  NuVec4MtxTransformVU0(out, out, vu0m);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714770
void NuRndrAnglesZX(NUVEC *direction, NUVEC *angles) {
  NUVEC rotated;
  angles->x = NuAtan2D(direction->z, direction->y);
  NuVecRotateX(&rotated, direction, -(i32)angles->x);
  angles->z = -(f32)NuAtan2D(rotated.x, rotated.y);
}

#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NU_POST_SPEED_PARAMETERS { // size 0x8c
  i32 enabled;                            // 0x00
  NUMTX previous;                         // 0x04
  NUMTX current;                          // 0x44
  f32 frame_time;                         // 0x84
  f32 scale;                              // 0x88
} NU_POST_SPEED_PARAMETERS;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NU_POST_DOF_PARAMETERS { // size 0x18
  i32 enabled;                          // 0x00
  f32 strength;                         // 0x04
  f32 near_distance;                    // 0x08
  f32 far_distance;                     // 0x0c
  i32 mode;                             // 0x10
  i32 bias;                             // 0x14
} NU_POST_DOF_PARAMETERS;

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct BURN_PARAMETERS { // size 0x54
  i32 enabled;                   // 0x00
  f32 start_angle;               // 0x04
  f32 min_intensity;             // 0x08
  f32 end_angle;                 // 0x0c
  f32 max_intensity;             // 0x10
  f32 intensity;                 // 0x14
  i32 intensity_mode;            // 0x18
  f32 dispersion;                // 0x1c
  f32 fragment_glow;             // 0x20
  f32 threshold;                 // 0x24
  i32 source_available;          // 0x28
  f32 source_direction_x;        // 0x2c
  f32 source_direction_y;        // 0x30
  f32 source_direction_z;        // 0x34
  f32 source_inner_radius;       // 0x38
  f32 source_inner_intensity;    // 0x3c
  f32 source_outer_radius;       // 0x40
  f32 source_outer_intensity;    // 0x44
  f32 source_falloff_power;      // 0x48
  f32 source_fade_start;         // 0x4c
  f32 source_fade_end;           // 0x50
} BURN_PARAMETERS;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nurndrlibscene_s { // size 0x218
  i32 scene_id;                   // 0x000
  u32 clear_flags;                // 0x004
  u32 clear_flags_08;             // 0x008
  i32 bg_colour;                  // 0x00c
  f32 clear_alpha;                // 0x010
  f32 viewport_x;                 // 0x014
  f32 viewport_y;                 // 0x018
  f32 calc_1c;                    // 0x01c
  f32 calc_20;                    // 0x020
  u32 render_frame_flags;         // 0x024
  u32 burnout_enabled;            // 0x028
  u8 burnout_intensity;           // 0x02c
  f32 burnout_flare;              // 0x030
  f32 burnout_threshold;          // 0x034
  i32 dyn_light_count;            // 0x038
  void *dyn_light_ptr;            // 0x03c
  i32 light_render_set;           // 0x040
  u8 opaque_44_48[0x4];           // 0x044
  u32 deferred_shading_enabled;   // 0x048

  union { // size 0xc

    struct {                // size 0xc
      f32 clear_alpha_4c;   // 0x04c
      u8 opaque_50_58[0x8]; // 0x050
    };

    f32 shadow_coefficients[3];
  }; // 0x04c

  union { // size 0x54

    struct {                 // size 0x54
      u32 bloom_enabled;     // 0x058
      u8 opaque_5c_ac[0x50]; // 0x05c
    };

    BURN_PARAMETERS burnout_parameters;
  }; // 0x058

  NU_POST_DOF_PARAMETERS dof;          // 0x0ac
  u32 texture_blend_enabled;           // 0x0c4
  i32 texture_blend_arg0;              // 0x0c8
  i32 texture_blend_arg1;              // 0x0cc
  NUVEC4 texture_blend_parameters;     // 0x0d0
  u32 motion_params_set;               // 0x0e0
  u32 motion_effect_set;               // 0x0e4
  NUMTX motion_previous;               // 0x0e8
  NUMTX motion_current;                // 0x128
  f32 motion_scale;                    // 0x168
  f32 motion_maximum;                  // 0x16c
  f32 motion_falloff;                  // 0x170
  u32 accumulation_params_set;         // 0x174
  u32 accumulation_effect_set;         // 0x178
  i32 accumulation_frames;             // 0x17c
  f32 accumulation_mode;               // 0x180
  f32 accumulation_blend;              // 0x184
  NU_POST_SPEED_PARAMETERS speed_blur; // 0x188
  i32 backbuffer_copy_texture;         // 0x214
} NURNDRLIBSCENE;

void AnimationDiagnosticNoOp(...);

extern NURNDRLIBSCENE currentScene;

struct Unk714980Block {
  u32 enabled; // 0x00
  u8 pad4[0x10 - 4];
  f32 f10;
  f32 f14;
  u8 pad18[0x24 - 0x18];
  f32 f24;
  u8 pad28[0x54 - 0x28];
};

// GLOBAL: LEGOBATMAN 0x029f2b88
extern Unk714980Block g_unk029f2b88;
// GLOBAL: LEGOBATMAN 0x029f2b98
extern f32 g_unk029f2b98;
// GLOBAL: LEGOBATMAN 0x029f2b9c
extern f32 g_unk029f2b9c;
// GLOBAL: LEGOBATMAN 0x029f2bac
extern f32 g_unk029f2bac;

// FUNCTION: LEGOBATMAN 0x00714980
void Unk_SetPostBlock(void *unused, Unk714980Block *src) {
  g_unk029f2b88 = *src;
  if (g_unk029f2b88.f14 == 0.0f || g_unk029f2b88.f10 == 0.0f ||
      g_unk029f2b88.f24 == 1.0f) {
    g_unk029f2b88.enabled = 0;
  }
}

struct Unk714a70Block {
  i32 enabled;
  f32 f4;
  f32 f8;
  f32 fc;
  i32 f10;
  i32 f14;
};
extern Unk714a70Block g_unk029f2bdc;
extern i32 g_unk029f3f9c;

// FUNCTION: LEGOBATMAN 0x007149e0
void Unk_007149e0(Unk714a70Block *src) {
  g_unk029f2bdc = *src;
  if ((f32)g_unk029f2bdc.f10 == 0.0f || g_unk029f2bdc.f4 == 0.0f ||
      g_unk029f2bdc.f8 == 0.0f) {
    g_unk029f2bdc.enabled = 0;
  }
  if (g_unk029f3f9c != 0) {
    g_unk029f2bdc.enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00714a70
void Unk_SetFogParams(f32 a, f32 b, f32 c) {
  g_unk029f2bdc.f4 = a;
  g_unk029f2bdc.enabled = 1;
  g_unk029f2bdc.f14 = 0;
  g_unk029f2bdc.f8 = b;
  g_unk029f2bdc.f10 = 3;
  g_unk029f2bdc.fc = c;
  if (a == 0.0f || b == 0.0f) {
    g_unk029f2bdc.enabled = 0;
  }
  if (g_unk029f3f9c != 0) {
    g_unk029f2bdc.enabled = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ba0
extern "C" void NuTextureBlendEffect(i32 arg0, i32 arg1, NUVEC4 *parameters) {
  currentScene.texture_blend_arg0 = arg0;
  currentScene.texture_blend_enabled = 1;
  currentScene.texture_blend_arg1 = arg1;
  currentScene.texture_blend_parameters = *parameters;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714bf0
extern "C" void NuCameraMotionBlurParams(const NUMTX *current) {
  currentScene.motion_params_set = 1;
  currentScene.motion_current = *current;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c10
extern "C" void NuCameraMotionBlurEffect(const NUMTX *previous,
                                         const NUMTX *current, f32 scale,
                                         f32 maximum, f32 falloff) {
  currentScene.motion_effect_set = 1;
  currentScene.motion_previous = *previous;
  currentScene.motion_current = *current;
  currentScene.motion_scale = scale;
  currentScene.motion_maximum = maximum;
  currentScene.motion_falloff = falloff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c60
extern "C" void NuAccumulationMotionBlurParams(i32 frames, f32 blend,
                                               f32 mode) {
  currentScene.accumulation_blend = blend;
  currentScene.accumulation_params_set = 1;
  currentScene.accumulation_frames = frames;
  currentScene.accumulation_mode = mode;
}

extern int g_shadowMethod;
extern char g_shadowsEnabled;
extern int g_unk0094c0a8;
extern int g_unk029f2b6c;

// FUNCTION: LEGOBATMAN 0x00714cd0
void UpdateShadowFlag(void) {
  if ((g_shadowMethod == 2 && g_shadowsEnabled) || g_unk0094c0a8 == 2) {
    g_unk029f2b6c = 1;
  } else {
    g_unk029f2b6c = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714d10
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value) {
  switch (index) {
  case 0:
    currentScene.shadow_coefficients[0] = value;
    break;
  case 1:
    currentScene.shadow_coefficients[1] = value;
    break;
  case 2:
    currentScene.shadow_coefficients[2] = value;
    break;
  default:
    AnimationDiagnosticNoOp();
    break;
  }
}

void NuMtxInv(numtx_s *m, numtx_s *m0);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714d50
extern "C" void NuDynamicLightingGetParameterfv(i32 parameter, f32 *out) {
  switch (parameter) {
  case 0:
    *out = currentScene.shadow_coefficients[0];
    break;
  case 1:
    *out = currentScene.shadow_coefficients[1];
    break;
  case 2:
    *out = currentScene.shadow_coefficients[2];
    break;
  default:
    AnimationDiagnosticNoOp();
    break;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714e20
void NuLightSpeedBlurOldCameraPos(NUMTX *camera) {
  NU_POST_SPEED_PARAMETERS *parameters = &currentScene.speed_blur;
  parameters->current = *camera;
  NuMtxInv(&parameters->current, &parameters->current);
}

extern i32 g_unk029f2d88;

struct Unk714e50Params {
  i32 v[7];
};
extern Unk714e50Params g_unk029f2d6c;
extern i32 g_unk029f2d84;

// FUNCTION: LEGOBATMAN 0x00714e50
void SetUnk029f2d6c(Unk714e50Params *p) {
  g_unk029f2d6c = *p;
  g_unk029f2d84 = 1;
}

// FUNCTION: LEGOBATMAN 0x00714e70
void SetUnk029f2d88(i32 v) { g_unk029f2d88 = v; }

extern i32 g_unk029f2b38;
extern f32 g_unk029f2b70;
extern i32 g_unk029f2b34;
extern i32 g_unk029f2b54;
extern i32 g_unk029f2b58;
extern i32 g_unk029f2b68;
extern i32 g_unk029f2b6c;
extern i32 g_unk029f2b7c;
extern i32 g_unk029f2b80;
extern i32 g_unk029f2b84;
extern i32 g_unk029f2bf4;
extern i32 g_unk029f2c14;
extern i32 g_unk029f2c10;
extern i32 g_unk029f2ca8;
extern i32 g_unk029f2ca4;
extern i32 g_unk029f2cbc;
extern i32 g_unk029f2d68;
extern i32 g_unk029f2d84;
extern i32 g_unk029f2d88;
extern i32 g_unk029f2b30;

// FUNCTION: LEGOBATMAN 0x00713a10
i32 FUN_00713a10(void) {
  g_unk029f2b38 = 0;
  g_unk029f2b70 = 0.0f;
  g_unk029f2b34 = 0;
  g_unk029f2b54 = 0;
  g_unk029f2b58 = 0;
  *(i32 *)&g_unk029f2b88 = 0;
  g_unk029f2b68 = 0;
  g_unk029f2b6c = 0;
  g_unk029f2b7c = 0;
  g_unk029f2b80 = 0;
  g_unk029f2b84 = 0;
  *(i32 *)&g_unk029f2bdc = 0;
  g_unk029f2bf4 = 0;
  g_unk029f2c14 = 0;
  g_unk029f2c10 = 0;
  g_unk029f2ca8 = 0;
  g_unk029f2ca4 = 0;
  g_unk029f2cbc = 0;
  g_unk029f2d68 = 0;
  g_unk029f2d84 = 0;
  g_unk029f2d88 = 0;
  g_unk029f2b30 = -1;
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ea0
extern "C" f32 NuCeilf(f32 value) {
  f32 result = (i32)value;
  if (result < value) {
    result += 1.0f;
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ee0
extern "C" f32 NuRndrClampf(f32 value, f32 minimum, f32 maximum) {
  return value < minimum ? minimum : (value > maximum ? maximum : value);
}
