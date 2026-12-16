// batman/pc/nusound.cpp (anchors 0x00535110 and 0x00535970).
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/nuvec.h"

// Sound object whose methods live past this file; only the ones called from
// here are declared.
struct UnkNuSoundObj {
  int Unk005398d0();
  int Unk005398f0();
  int Unk00539910();
  int Unk005399c0();
};

// GLOBAL: LEGOBATMAN 0x009e6de0
int g_nuSoundUnk009e6de0;
// GLOBAL: LEGOBATMAN 0x009e6de8
UnkNuSoundObj *g_nuSoundObjs[2];
// GLOBAL: LEGOBATMAN 0x009e6e18
int g_nuSoundUnk009e6e18;
// GLOBAL: LEGOBATMAN 0x0094eabc
extern int g_unk0094eabc;

extern int g_nuSoundUnk009e7b48;

extern void *g_unk009e6e20;
extern char g_unk029f3d20[];

extern int g_nuSoundInitialised;
struct UnkNuSoundObjResume {
  void FUN_00539a60();
};

// FUNCTION: LEGOBATMAN 0x00533cb0
void _NuSoundSystemResume(void) {
  if (g_nuSoundInitialised) {
    ((UnkNuSoundObjResume *)g_nuSoundObjs[0])->FUN_00539a60();
    ((UnkNuSoundObjResume *)g_nuSoundObjs[1])->FUN_00539a60();
  }
}

extern int g_unk0094ead0;
struct NuSoundVolVtbl {
  char pad[0x3c];
  void(__stdcall *set_volume)(void *self, int value);
};
struct NuSoundVolIf {
  NuSoundVolVtbl *vt;
};

// FUNCTION: LEGOBATMAN 0x00533cf0
void NuSoundSetVolumeI(NuSoundVolIf *self, int volume) {
  volume += g_unk0094ead0;
  volume &= (volume > 0) - 1;
  int v = volume;
  if (0) {
  }
  if (v < -10000) {
    v = -10000;
  }
  self->vt->set_volume(self, v);
}

// FUNCTION: LEGOBATMAN 0x00533d20
void NuSoundSetVolumeF(NuSoundVolIf *self, float volume) {
  int w = (int)volume;
  w += g_unk0094ead0;
  w &= (w > 0) - 1;
  int v = w;
  if (v < -10000) {
    v = -10000;
  }
  self->vt->set_volume(self, v);
}

// FUNCTION: LEGOBATMAN 0x00533d90
void *FUN_00533d90(void) {
  return g_unk009e6e20 ? g_unk009e6e20 : g_unk029f3d20;
}

struct Unk533e40If;
struct Unk533e40Vtbl {
  void *f0;
  void *f4;
  void(__stdcall *release)(Unk533e40If *);
};
struct Unk533e40If {
  Unk533e40Vtbl *vt;
};
struct Unk533e40Slot {
  Unk533e40If *obj;
  char pad4[0x404 - 4];
  unsigned char flag;
  char pad405[0x40c - 0x405];
};
struct Unk533e40Obj {
  char pad0[0xd0c];
  Unk533e40Slot *slots;
  void FreeSlot(int i);
};
extern char g_unk009e6db4[];
extern void(__stdcall *g_unk02a17938)(void *);
extern void(__stdcall *g_unk02a17934)(void *);

struct Unk539b10Shut {
  void Shutdown();
  void *dtor(unsigned flags);
};
void operator delete(void *);

// FUNCTION: LEGOBATMAN 0x00533da0
void *Unk539b10Shut::dtor(unsigned flags) {
  Shutdown();
  if (flags & 1)
    operator delete(this);
  return this;
}

// STUB: LEGOBATMAN 0x00533e40
void Unk533e40Obj::FreeSlot(int i) {
  g_unk02a17938(g_unk009e6db4);
  if (slots[i].obj) {
    slots[i].obj->vt->release(slots[i].obj);
    slots[i].obj = 0;
  }
  slots[i].obj = 0;
  slots[i].flag = 0;
  g_unk02a17934(g_unk009e6db4);
}

#include <stdlib.h>

struct Unk534bd0Vtbl {
  char pad0[0x44];
  void(__stdcall *setVol)(void *, int);
};
struct Unk534bd0Obj {
  Unk534bd0Vtbl *vt;
};
struct Unk534bd0Ent {
  char pad0[0xc];
  Unk534bd0Obj *obj;
  char pad10[0xc];
  int slot;
  char pad20[0x14];
};
struct Unk534bd0Slot {
  char pad0[0x408];
  int rate;
};
struct Unk534bd0Mgr {
  Unk534bd0Ent ents[1];
  char padx[0xd0c - 0x34];
  Unk534bd0Slot *slots;
  void FUN_00534bd0(int i, int v);
};

struct Unk5340f0Slot {
  char pad0[4];
  char name[0x400];
  unsigned char flag;
  char pad405[0x40c - 0x405];
};
struct Unk5340f0Obj {
  char pad0[0xd0c];
  Unk5340f0Slot *slots;
  void FUN_005340f0(const char *name, int i);
};
extern "C" int NuStrCpy(char *dst, const char *src);
extern "C" void NuStrLwr(char *dst, const char *src);
extern "C" int NuStrLen(const char *s);
extern "C" void NuStrCat(char *dst, const char *src);
extern char *g_unk0094eaa0;

// FUNCTION: LEGOBATMAN 0x005340f0
void Unk5340f0Obj::FUN_005340f0(const char *name, int i) {
  slots[i].flag = 1;
  NuStrCpy(slots[i].name, name);
  NuStrLwr(slots[i].name, slots[i].name);
  int len = NuStrLen(name);
  if (len > 2) {
    if (slots[i].name[len - 1] == 'l' && slots[i].name[len - 2] == '_') {
      slots[i].name[len - 2] = 0;
    }
  }
  NuStrCat(slots[i].name, g_unk0094eaa0);
}

struct Unk534ac0If;
struct Unk534ac0Vt {
  int(__stdcall *query)(void *, const void *, Unk534ac0If **);
  char pad4[0x40 - 4];
  void(__stdcall *f40)(Unk534ac0If *, float, int);
  void(__stdcall *f44)(Unk534ac0If *, float, int);
  void(__stdcall *f48)(Unk534ac0If *, int, int);
  void(__stdcall *f4c)(Unk534ac0If *, float, float, float, int);
};
struct Unk534ac0If {
  Unk534ac0Vt *vt;
};
struct Unk534ac0Ent {
  Unk534ac0If *obj;
  Unk534ac0If *obj3d;
};
struct Unk534ac0Mgr {
  char pad0[0xc];
  Unk534ac0Ent ents[1];
  void FUN_00534ac0(int i, float *pos, int flag);
};
extern const char g_unk008a6aa4[];
extern const float g_unk00851344;

struct Unk5346b0If;
struct Unk5346b0Vt {
  char pad0[0x14];
  int(__stdcall *f14)(Unk5346b0If *, Unk533e40If *, void *);
};
struct Unk5346b0If {
  Unk5346b0Vt *vt;
};
struct Unk5346b0Ent {
  Unk533e40If *obj;
  char pad4[4];
  void *slot;
  char padc[4];
  int arg;
  char pad14[0x34 - 0x14];
};
struct Unk5346b0Obj {
  char pad0[0xc];
  Unk5346b0Ent ents[64];
  Unk533e40Slot *slots;
  int count;
  char pad_d14[4];
  Unk5346b0If *dev;
  int FUN_005346b0(int i, int flag);
};
extern int g_unk0094d3a0;
void Unk_00533c60(void);

// STUB: LEGOBATMAN 0x005346b0
int Unk5346b0Obj::FUN_005346b0(int i, int flag) {
  int lo;
  int hi;
  int j;
  int hr;
  Unk533e40If *o;
  if (dev == 0) {
    return -1;
  }
  if (g_unk0094d3a0 == 0) {
    return -1;
  }
  if (slots == 0) {
    return -1;
  }
  if (slots[i].flag == 0) {
    return -1;
  }
  if (flag != 0) {
    lo = 0x20;
    hi = lo + 0x20;
  } else {
    lo = 0;
    hi = 0x20;
  }
  for (j = lo; j < hi; j++) {
    if (ents[j].obj == 0) {
      hr = 0x80004005;
      g_unk02a17938(g_unk009e6db4);
      o = slots[i].obj;
      if (o != 0) {
        hr = dev->vt->f14(dev, o, &ents[j]);
      }
      g_unk02a17934(g_unk009e6db4);
      if (hr >= 0) {
        ents[j].arg = i;
        ents[j].slot = &slots[i];
        count++;
        return j;
      }
      Unk_00533c60();
      return -1;
    }
  }
  return -1;
}

struct Unk534980Ent {
  char pad0[0x10];
  int k;
  int arg;
  char pad18;
  char flag;
  char pad1a[0x34 - 0x1a];
};
struct Unk534980Obj : Unk5346b0Obj {
  bool FUN_00534980(int a, int b, int *out);
};

struct Unk5348d0Vt {
  char pad0[8];
  void(__stdcall *rel)(void *);
  char pad0c[0x48 - 0xc];
  void(__stdcall *stop)(void *);
};
struct Unk5348d0Iface {
  Unk5348d0Vt *vt;
};
struct Unk5348d0Ent {
  char pad0[0xc];
  Unk5348d0Iface *a;
  Unk5348d0Iface *b;
  char pad14[0x34 - 0x14];
};
struct Unk5348d0Obj {
  Unk5348d0Ent ents[1];
  char pad34[0xd10 - 0x34];
  int count;
  void FUN_005348d0(int i);
};
extern "C" void *memset(void *, int, unsigned int);

struct Unk5347c0Vt {
  char pad0[0x24];
  int(__stdcall *getstatus)(void *, unsigned *);
  char pad28[8];
  int(__stdcall *play)(void *, int, int, int);
  char pad34[8];
  int(__stdcall *setvol)(void *, int);
  char pad40[4];
  int(__stdcall *setfreq)(void *, int);
};
struct Unk5347c0If {
  Unk5347c0Vt *vt;
};
struct Unk5347c0Ent {
  char pad0[0xc];
  Unk5347c0If *obj;
  char pad10[8];
  int f18;
  int slot;
  char pad20[0x14];
};
struct Unk5347c0Obj {
  Unk5347c0Ent ents[1];
  char pad34[0xd0c - 0x34];
  char *tab;
  void FUN_005347c0(int i, char b, float f, int v);
};
int FUN_0073c990(float v);
void Unk_00533c40(void);

// STUB: LEGOBATMAN 0x005347c0
void Unk5347c0Obj::FUN_005347c0(int i, char b, float f, int v) {
  int off = i * 0x34;
  Unk5347c0Ent *e = (Unk5347c0Ent *)((char *)this + off);
  Unk5347c0If *o = e->obj;
  if (o == 0) {
    return;
  }
  e->f18 = 0;
  if (b) {
    e->f18 = 1;
  }
  int a = (int)f + g_unk0094ead0;
  a &= (a > 0) - 1;
  if (a < -10000) {
    a = -10000;
  }
  int hr = o->vt->setvol(o, a);
  if (hr < 0) {
    ((void (*)(int))Unk_00533c60)(hr);
  }
  *(int *)((char *)e + 0x3c) = v;
  int sv = *(int *)(tab + e->slot * 0x40c + 0x408);
  int av = abs(abs(v));
  int r = (av * sv / 4096 * 48) / (sv / 1000);
  o = e->obj;
  o->vt->setfreq(o, r);
  unsigned st;
  o = e->obj;
  o->vt->getstatus(o, &st);
  if (!(st & 1)) {
    o = e->obj;
    o->vt->play(o, 0, 0, e->f18);
    return;
  }
  Unk_00533c40();
}

// STUB: LEGOBATMAN 0x005348d0
void Unk5348d0Obj::FUN_005348d0(int i) {
  Unk5348d0Ent *e = &ents[i];
  Unk5348d0Iface **pa = &e->a;
  if (*pa) {
    if (e->b) {
      e->b->vt->rel(e->b);
    }
    (*pa)->vt->stop(*pa);
    (*pa)->vt->rel(*pa);
    *pa = 0;
    e->b = 0;
    count--;
  }
  memset(pa, 0, 0x34);
}

// FUNCTION: LEGOBATMAN 0x00534980
bool Unk534980Obj::FUN_00534980(int a, int b, int *out) {
  if (g_unk0094d3a0 == 0) {
    *out = -1;
    return false;
  }
  for (int j = 0; j < 64; j++) {
    Unk534980Ent *e = (Unk534980Ent *)((char *)this + 0xc) + j;
    if (e->k == b && e->arg == a && e->flag == 0) {
      *out = j;
      return true;
    }
  }
  *out = FUN_005346b0(b, 1);
  return false;
}

extern float g_unk0094eaa8;
extern float g_unk0094eaac;
void NuVecInvMtxRotateTranslate(NUVEC *out, NUVEC *v, NUMTX *m);
extern "C" float NuVecMagSqr(NUVEC *v);
extern "C" float NuFsqrt(float f);
int FUN_0073c990(float v);
// STUB: LEGOBATMAN 0x005349f0
static int FUN_005349f0(NUVEC *out, NUVEC *v, int n) {
  NUMTX *m = (NUMTX *)g_unk009e6e20;
  if (!m) {
    m = (NUMTX *)g_unk029f3d20;
    g_unk009e6e20 = (void *)m;
  }
  if (!(g_unk0094eaac < g_unk0094eaa8)) {
    g_unk0094eaa8 = g_unk0094eaac;
  }
  NuVecInvMtxRotateTranslate(out, v, m);
  float d = NuVecMagSqr(out);
  if (d > g_unk0094eaa8 * g_unk0094eaa8) {
    return 0;
  }
  d = NuFsqrt(d);
  if (g_unk0094eaac < d) {
    d = (d - g_unk0094eaa8) / (g_unk0094eaac - g_unk0094eaa8);
  } else {
    d = 1.0f;
  }
  return FUN_0073c990((float)n * d);
}

// FUNCTION: LEGOBATMAN 0x00534ac0
void Unk534ac0Mgr::FUN_00534ac0(int i, float *pos, int flag) {
  Unk534ac0Ent *e = (Unk534ac0Ent *)((char *)&ents[0] + i * 0x34);
  int imm = (flag == 0);
  if (e->obj3d == 0) {
    if (e->obj->vt->query(e->obj, g_unk008a6aa4, &e->obj3d) < 0) {
      return;
    }
    e->obj3d->vt->f40(e->obj3d, g_unk00851344, imm);
    e->obj3d->vt->f44(e->obj3d, g_unk00851344, imm);
    e->obj3d->vt->f48(e->obj3d, 1, imm);
  }
  e->obj3d->vt->f4c(e->obj3d, pos[0], pos[1], pos[2], imm);
}

struct Unk534600Ent {
  Unk533e40If *obj;
  char pad4[0x34 - 4];
};
struct Unk534600Obj {
  int field0;
  char pad4[8];
  Unk534600Ent ents[64];
  Unk533e40Slot *slots;
  int field_d10;
  void FUN_00534600();
};
extern char g_unk009e6d98[];
extern int g_unk009e6de4;

// FUNCTION: LEGOBATMAN 0x00534600
void Unk534600Obj::FUN_00534600() {
  int i;
  g_unk02a17938(g_unk009e6d98);
  for (i = 0; i < 64; i++) {
    if (ents[i].obj != 0) {
      ents[i].obj->vt->release(ents[i].obj);
      ents[i].obj = 0;
    }
  }
  for (i = 0; i < g_unk009e6de4; i++) {
    Unk533e40If *o = slots[i].obj;
    Unk533e40Slot *s = &slots[i];
    if (o != 0) {
      o->vt->release(s->obj);
      slots[i].obj = 0;
    }
    slots[i].flag = 0;
    *(&slots[i].flag + 1) = 0;
  }
  field_d10 = 0;
  field0 = 0;
  g_unk02a17934(g_unk009e6d98);
}

extern float g_nuSoundVolumeTable[0x4000];
struct Unk534b60Vt {
  char pad[0x3c];
  int(__stdcall *set_volume)(void *self, int value);
};
struct Unk534b60If {
  Unk534b60Vt *vt;
};
struct Unk534b60Ent {
  char pad0[0xc];
  Unk534b60If *obj;
  char pad1[0x30 - 0x10];
  int vol;
};
struct Unk534b60Mgr {
  void FUN_00534b60(int i, int v);
};

// FUNCTION: LEGOBATMAN 0x00534b60
void Unk534b60Mgr::FUN_00534b60(int i, int v) {
  Unk534b60Ent *e = (Unk534b60Ent *)((char *)this + i * 0x34);
  Unk534b60If *o = e->obj;
  e->vol = v;
  if (o) {
    int idx = v;
    if (idx > 0x3fff)
      idx = 0;
    int w = (int)g_nuSoundVolumeTable[idx];
    w += g_unk0094ead0;
    w &= (w > 0) - 1;
    if (w < -10000)
      w = -10000;
    int r = o->vt->set_volume(o, w);
    if (r < 0)
      ((void (*)(int))Unk_00533c60)(r);
  }
}

// FUNCTION: LEGOBATMAN 0x00534bd0
void Unk534bd0Mgr::FUN_00534bd0(int i, int v) {
  Unk534bd0Ent *e;
  if (ents[i].obj) {
    e = &ents[i];
    int &val = *(int *)((char *)e + 0x3c);
    if (v < 0 && val < 0)
      return;
    if (val != v) {
      val = v;
      int r = slots[e->slot].rate;
      int a = abs(abs(v));
      e->obj->vt->setVol(e->obj, ((a * r) / 4096) * 48 / (r / 1000));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00534c60
int NuSoundGetUnk009e7b48(void) { return g_nuSoundUnk009e7b48; }

extern unsigned char g_unk009e7b44;
// FUNCTION: LEGOBATMAN 0x00534c70
int FUN_00534c70(int v) {
  int old = g_unk009e7b44;
  g_unk009e7b44 = v != 0;
  return old;
}

#include <windows.h>
struct UnkNuSoundInitParam {
  unsigned int *mem;
  unsigned int limit;
  int pad8;
  int f0c;
  int count;
};
struct UnkNuSoundChannel;
extern UnkNuSoundChannel *g_nuSoundChannels;
extern int g_nuSoundUnk009e6de4;
extern HANDLE g_nuSoundThreadEvent;
extern int g_nuSoundThreadRunning;
extern int g_nuSoundInitialised;

void FUN_00533c40(void);
void FUN_00533c60(void);
void FUN_00534c90(int a, int b, int c);
DWORD WINAPI FUN_00534e00(LPVOID p);

// STUB: LEGOBATMAN 0x00534ff0
int NuSoundInitPS(UnkNuSoundInitParam *p) {
  g_nuSoundChannels = (UnkNuSoundChannel *)((*p->mem + 3) & ~3);
  *p->mem = (*p->mem + 3) & ~3;
  *p->mem += p->count * 0x40c;
  if (*p->mem > p->limit)
    FUN_00533c40();
  memset(g_nuSoundChannels, 0, p->count * 0x40c);
  g_nuSoundUnk009e6de4 = p->count;
  int z = 0;
  if (p->f0c)
    FUN_00534c90(p->f0c, z, z);
  InitializeCriticalSection((CRITICAL_SECTION *)g_unk009e6db4);
  InitializeCriticalSection((CRITICAL_SECTION *)g_unk009e6d98);
  g_nuSoundThreadEvent = CreateEventA(0, 0, 0, "SpotManager Event");
  if (g_nuSoundThreadEvent) {
    g_nuSoundThreadRunning = (int)CreateThread(0, 0, FUN_00534e00, 0, 4, 0);
    if (!g_nuSoundThreadRunning) {
      FUN_00533c60();
      CloseHandle(g_nuSoundThreadEvent);
      g_nuSoundThreadEvent = 0;
    }
    SetThreadPriority((HANDLE)g_nuSoundThreadRunning, -2);
    ResumeThread((HANDLE)g_nuSoundThreadRunning);
  } else {
    FUN_00533c60();
  }
  g_nuSoundInitialised = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00535660
int NuSoundUnk00535660(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk005398d0();
}

// FUNCTION: LEGOBATMAN 0x00535680
int NuSoundUnk00535680(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk00539910();
}

// FUNCTION: LEGOBATMAN 0x005356a0
int NuSoundUnk005356a0(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk005398f0();
}

// FUNCTION: LEGOBATMAN 0x00535720
int NuSoundGetStateUnk(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk005399c0();
}

// Both calls are NuSoundGetStateUnk inlined.
// FUNCTION: LEGOBATMAN 0x00535740
int NuSoundUnk00535740(int flag) {
  if (flag == 0)
    return NuSoundGetStateUnk(g_nuSoundUnk009e6de0);
  return NuSoundGetStateUnk(g_unk0094eabc);
}

// FUNCTION: LEGOBATMAN 0x00535930
void NuSoundSetUnk009e6e18(int value) { g_nuSoundUnk009e6e18 = value; }

// 0x40c-byte per-channel records; only the byte at +0x404 is known.
struct UnkNuSoundChannel {
  unsigned char pad[0x404];
  unsigned char active;
  unsigned char pad2[0x40c - 0x405];
};

// Methods live past this file; thiscall on the global object below.
struct UnkNuSoundMgr {
  int Unk005346b0(int chan, int zero);
  void Unk005347c0(int handle, int zero, float value, int zero2);
};
struct UnkNuSoundObjVol {
  void Unk00539930(int value);
};

// GLOBAL: LEGOBATMAN 0x009e7b3c
UnkNuSoundChannel *g_nuSoundChannels;
// GLOBAL: LEGOBATMAN 0x0094eae4
extern int g_nuSoundVolumeScale;
// GLOBAL: LEGOBATMAN 0x009d6d98
extern float g_nuSoundVolumeTable[0x4000];
// GLOBAL: LEGOBATMAN 0x009e6e30
UnkNuSoundMgr g_nuSoundMgr;
// GLOBAL: LEGOBATMAN 0x0094eacc
extern int g_unk0094eacc;

// Inlined wherever the table is indexed.
static float NuSoundVolume(int vol) {
  if (vol > 0x3fff)
    vol = 0;
  return g_nuSoundVolumeTable[vol];
}

// Only the first two parameters are used; the rest match the callers.
// FUNCTION: LEGOBATMAN 0x005352a0
void NuSoundUnk005352a0(int chan, int vol, int p3, int p4, float p5, int p6,
                        float p7, float p8, int p9) {
  if (g_nuSoundChannels && g_nuSoundChannels[chan].active) {
    if (g_nuSoundVolumeScale != 0x4000)
      vol = g_nuSoundVolumeScale * vol >> 15;
    int handle = g_nuSoundMgr.Unk005346b0(chan, 0);
    if (handle > -1)
      g_nuSoundMgr.Unk005347c0(handle, 0, NuSoundVolume(vol), 0);
  }
}

void NuSoundUnk00535360(int, int, int, int, int, float, int, float, float, int);

// FUNCTION: LEGOBATMAN 0x00535320
void NuSoundUnk00535320(int p1, int p2, int p3, int p4, float p5, int p6,
                        float p7, float p8) {
  NuSoundUnk005352a0(p1, p2, p3, p4, p5, p6, p7, p8, 0);
}

// FUNCTION: LEGOBATMAN 0x00535470
void NuSoundUnk00535470(int p1, int p2, int p3, int p4, int p5, float p6,
                        int p7, float p8, float p9) {
  NuSoundUnk00535360(p1, p2, p3, p4, p5, p6, p7, p8, p9, 0);
}

// FUNCTION: LEGOBATMAN 0x005356c0
void NuSoundUnk005356c0(int which, int vol) {
  if (which)
    which = 1;
  int value = (int)NuSoundVolume(vol) + g_unk0094eacc;
  if (value < -10000)
    value = -10000;
  ((UnkNuSoundObjVol *)g_nuSoundObjs[which])->Unk00539930(value);
}

void *Unk006e1d50(int size, const char *file, int line);
void Unk00533c40();
extern "C" void *memset(void *, int, unsigned int);

// GLOBAL: LEGOBATMAN 0x009e6dd0
int g_nuSoundUnk009e6dd0;
// GLOBAL: LEGOBATMAN 0x009e6dd8
int g_nuSoundUnk009e6dd8;
// GLOBAL: LEGOBATMAN 0x009e6ddc
void *g_nuSoundUnk009e6ddc;

// FUNCTION: LEGOBATMAN 0x00535970
void NuSoundUnk00535970(int value, int count) {
  if (g_nuSoundUnk009e6dd8 != count) {
    if (g_nuSoundUnk009e6ddc)
      Unk00533c40();
    g_nuSoundUnk009e6ddc = Unk006e1d50(count * 2, ".\\pc\\nusound.cpp", 0x8c4);
    memset(g_nuSoundUnk009e6ddc, 0, count * 2);
  }
  g_nuSoundUnk009e6dd8 = count;
  g_nuSoundUnk009e6dd0 = value;
}

struct UnkNuSoundObjPlay {
  int Unk005398d0();
  void Unk00539860(void *channelData, float value);
  void Unk005398b0(unsigned int flags);
};

struct UnkNuSoundRequest {
  unsigned char pad[8];
  int which;
  int chan;
  int unk10;
  unsigned char pad2[0x1c - 0x14];
  int unk1c;
  float unk20;
};

struct Unk009e6db0Record {
  unsigned char pad[8];
  int unk8;
  unsigned char pad2[0x1c - 0xc];
};

// GLOBAL: LEGOBATMAN 0x0094eab8
extern int g_unk0094eab8;
// GLOBAL: LEGOBATMAN 0x0094eac0
extern int g_unk0094eac0;
// GLOBAL: LEGOBATMAN 0x009e6db0
Unk009e6db0Record *g_nuSoundUnk009e6db0;

// FUNCTION: LEGOBATMAN 0x00535780
void NuSoundUnk00535780(UnkNuSoundRequest *req) {
  int a, b;
  if (req->which) {
    a = g_unk0094eabc;
    b = g_unk0094eac0;
  } else {
    a = g_nuSoundUnk009e6de0;
    b = g_unk0094eab8;
  }
  if (req->unk10 == -1)
    req->unk10 = req->chan + 1;
  if (a != -1 && b != -1) {
    unsigned int flags = 0;
    if (req->unk1c == 0)
      flags = 2;
    if (g_nuSoundUnk009e6db0 && g_nuSoundUnk009e6db0[req->chan].unk8 == 0)
      flags |= 1;
    ((UnkNuSoundObjPlay *)g_nuSoundObjs[req->which])->Unk005398d0();
    ((UnkNuSoundObjPlay *)g_nuSoundObjs[req->which])
        ->Unk00539860(&g_nuSoundChannels[req->chan].pad[4], req->unk20);
    ((UnkNuSoundObjPlay *)g_nuSoundObjs[req->which])->Unk005398b0(flags);
  }
}

#include <windows.h>

void Unk006e2090(void *ptr, const char *file, int line);
struct UnkNuSoundObjDtor {
  ~UnkNuSoundObjDtor();
};

// GLOBAL: LEGOBATMAN 0x009d6d94
extern int g_nuSoundInitialised;
// GLOBAL: LEGOBATMAN 0x009e6e0c
HANDLE g_nuSoundThreadEvent;
// GLOBAL: LEGOBATMAN 0x009e6e10
int g_nuSoundThreadRunning;
// GLOBAL: LEGOBATMAN 0x009e6e14
unsigned char g_nuSoundThreadQuit;

// FUNCTION: LEGOBATMAN 0x00535110
void NuSoundShutdown() {
  if (g_nuSoundInitialised) {
    if (g_nuSoundObjs[1])
      delete (UnkNuSoundObjDtor *)g_nuSoundObjs[1];
    if (g_nuSoundObjs[0])
      delete (UnkNuSoundObjDtor *)g_nuSoundObjs[0];
    g_nuSoundObjs[1] = 0;
    g_nuSoundObjs[0] = 0;
    if (g_nuSoundThreadEvent && g_nuSoundThreadRunning) {
      g_nuSoundThreadQuit = 1;
      SetEvent(g_nuSoundThreadEvent);
      while (g_nuSoundThreadRunning)
        Sleep(10);
      DeleteObject(g_nuSoundThreadEvent);
      g_nuSoundThreadEvent = 0;
      g_nuSoundThreadRunning = 0;
    }
    if (g_nuSoundUnk009e6ddc)
      Unk006e2090(g_nuSoundUnk009e6ddc, ".\\pc\\nusound.cpp", 0x72f);
    g_nuSoundUnk009e6ddc = 0;
    g_nuSoundInitialised = 0;
  }
}

struct UnkNuSoundMgr2 {
  int Unk005346b0(int chan, int zero);
  void Unk005347c0(int handle, int zero, float value, int p);
  void Unk00534ac0(int handle, void *local, int flag);
};

// GLOBAL: LEGOBATMAN 0x009e7bd8
extern float g_nuSoundListenerPos[3];
// GLOBAL: LEGOBATMAN 0x009e7be4
extern float g_nuSoundUnk009e7be4[9];
// GLOBAL: LEGOBATMAN 0x009e6df4
extern int g_nuSoundUnk009e6df4;

// FUNCTION: LEGOBATMAN 0x00535360
void NuSoundUnk00535360(const float *pos, int chan, int vol, int p4, int p5,
                        float p6, int p7, float p8, float p9, int p10) {
  NUVEC local;
  if (g_nuSoundChannels && g_nuSoundChannels[chan].active &&
      (pos < g_nuSoundUnk009e7be4 || pos > g_nuSoundUnk009e7be4 + 9 ||
       pos[0] != g_nuSoundListenerPos[0] || pos[1] != g_nuSoundListenerPos[1] ||
       pos[2] != g_nuSoundListenerPos[2])) {
    if (g_nuSoundVolumeScale != 0x4000)
      vol = g_nuSoundVolumeScale * vol >> 15;
    int v = FUN_005349f0(&local, (NUVEC *)pos, vol);
    if (v) {
      int handle = ((UnkNuSoundMgr2 *)&g_nuSoundMgr)->Unk005346b0(chan, 0);
      if (handle > -1) {
        ((UnkNuSoundMgr2 *)&g_nuSoundMgr)->Unk00534ac0(handle, &local, 1);
        ((UnkNuSoundMgr2 *)&g_nuSoundMgr)
            ->Unk005347c0(handle, 0, NuSoundVolume(v), p5);
        g_nuSoundUnk009e6df4++;
      }
    }
  }
}

struct Unk5ctlEnt {
  const float *pos;
  bool active;
  char pad5[3];
  float f8;
  float fc;
  int vol;
  int f14;
  int f18;
  char pad1c[0x34 - 0x1c];
};
// GLOBAL: LEGOBATMAN 0x009e6e50
extern Unk5ctlEnt g_unk009e6e50[];
extern int g_unk009e6e00;
extern int g_unk009e6df8;
extern int g_unk009e6dfc;
extern int g_unk0094ead8;

// STUB: LEGOBATMAN 0x005354c0
void NuSoundPlay3dLoopSfx(const float *pos, int chan, int vol, int p4, int p5) {
  NUVEC local;
  int v;
  int h;
  if (g_nuSoundChannels && g_nuSoundChannels[chan].active &&
      (pos < g_nuSoundUnk009e7be4 || pos > g_nuSoundUnk009e7be4 + 9 ||
       pos[0] != g_nuSoundListenerPos[0] || pos[1] != g_nuSoundListenerPos[1] ||
       pos[2] != g_nuSoundListenerPos[2])) {
    if (g_nuSoundVolumeScale != 0x4000)
      vol = g_nuSoundVolumeScale * vol >> 15;
    v = FUN_005349f0(&local, (NUVEC *)pos, vol);
    if (v) {
      bool r =
          ((Unk534980Obj *)&g_nuSoundMgr)->FUN_00534980((int)pos, chan, &h);
      if (h > -1) {
        g_unk009e6e50[h].pos = pos;
        g_unk009e6e50[h].active = true;
        g_unk009e6e50[h].f8 = g_unk0094eaac;
        g_unk009e6e50[h].fc = g_unk0094eaa8;
        g_unk009e6e50[h].vol = vol;
        g_unk009e6e50[h].f14 = g_unk009e6e00;
        g_unk009e6e50[h].f18 = g_unk0094ead8;
        if (!r) {
          ((Unk534ac0Mgr *)&g_nuSoundMgr)->FUN_00534ac0(h, (float *)&local, 1);
          if (v > 0x3fff)
            v = 0;
          ((Unk5347c0Obj *)&g_nuSoundMgr)
              ->FUN_005347c0(h, 1, g_nuSoundVolumeTable[v], p5);
          g_unk009e6df8++;
        } else {
          ((Unk534ac0Mgr *)&g_nuSoundMgr)->FUN_00534ac0(h, (float *)&local, 0);
          ((Unk534b60Mgr *)&g_nuSoundMgr)->FUN_00534b60(h, v);
          ((Unk534bd0Mgr *)&g_nuSoundMgr)->FUN_00534bd0(h, p5);
          g_unk009e6dfc++;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005359f0
void Unk_005359f0(void) {}

// FUNCTION: LEGOBATMAN 0x00535a00
void Unk_00535a00(void) {}

// FUNCTION: LEGOBATMAN 0x00535a80
void Unk_00535a80(void) {}

// FUNCTION: LEGOBATMAN 0x00535b60
extern "C" void NuSoundAddRumble() {}

#include "../../nu2api/numath/nuinline_unk.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00533c70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void Unk00533c60();

// FUNCTION: LEGOBATMAN 0x00535b70
void Unk_00535b70(void) {}

// FUNCTION: LEGOBATMAN 0x00535b80
void Unk_00535b80(void) {}

// FUNCTION: LEGOBATMAN 0x00535b90
void Unk_00535b90(void) {}

extern int g_unk009e6e28;
// FUNCTION: LEGOBATMAN 0x00535bf0
bool FUN_00535bf0(void) { return g_unk009e6e28 != 0; }

// FUNCTION: LEGOBATMAN 0x00535c00
void Unk_00535c00(void) {}

// FUNCTION: LEGOBATMAN 0x00535c10
extern "C" void NuSoundStopStereo(int id) {
  char text[0x40];
  sprintf(text, ">>> NuSoundStopStereo %d", id);
  Unk00533c60();
  (id == g_nuSoundUnk009e6de0 ? g_nuSoundObjs[0] : g_nuSoundObjs[1])
      ->Unk005398d0();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nusound(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern i32 g_unk0094ead8;

// FUNCTION: LEGOBATMAN 0x00535c70
void NuSoundSetScaledValue(f32 v) { g_unk0094ead8 = (i32)(v * 1000.0); }

// FUNCTION: LEGOBATMAN 0x00535c90
void Unk_00535c90(void) {}

// FUNCTION: LEGOBATMAN 0x00535cb0
void Unk_00535cb0(void) {}

// FUNCTION: LEGOBATMAN 0x00535d80
int ReturnZero_00535d80(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00535db0
int ReturnZero_00535db0(void) { return 0; }

struct Unk535df0Vt {
  void *v0;
  void *v1;
  void(__stdcall *Release)(void *self);
};
struct Unk535df0If {
  Unk535df0Vt *vt;
};
struct Unk535df0Ent {
  Unk535df0If *obj;
  char pad4[0x40c - 4];
};

#include <math.h>
struct Unk534c90Rec {
  char *name;
  char pad4[8];
  int f0c;
  char pad10[0x1c - 0x10];
};
struct Unk533eb0Mgr {
  void FUN_00533eb0(int a, int b, int c);
};
extern int g_nuSoundUnk009e6dcc;
extern "C" void NuFileGetAppDirectory(char *dest);

// STUB: LEGOBATMAN 0x00534c90
void FUN_00534c90(int a, int b, int c) {
  Unk534c90Rec *rec = (Unk534c90Rec *)a;
  char path[0x800];
  char appdir[0x800];
  int n;
  int i;
  if (g_nuSoundUnk009e6db0 == 0)
    ((Unk533eb0Mgr *)&g_nuSoundMgr)->FUN_00533eb0(0, 0, 1);
  else
    ((Unk534600Obj *)&g_nuSoundMgr)->FUN_00534600();
  n = 0;
  g_nuSoundUnk009e6db0 = (Unk009e6db0Record *)rec;
  g_nuSoundUnk009e6dcc = 0;
  if (rec->f0c != -1) {
    Unk534c90Rec *p = rec;
    do {
      if (n >= g_nuSoundUnk009e6de4) {
        g_nuSoundUnk009e6dcc = n;
        FUN_00533c60();
        goto done;
      }
      p++;
      n++;
    } while (p->f0c != -1);
    g_nuSoundUnk009e6dcc = n;
  }
done:
  for (i = 0; i <= 0x3fff; i++) {
    if (i == 0) {
      g_nuSoundVolumeTable[0] = -10000.0f;
    } else {
      float f = (float)i / 16383.0;
      f = (float)log10(f);
      g_nuSoundVolumeTable[i] = f * 2000.0;
    }
  }
  for (i = 0; i < n; i++) {
    Unk534c90Rec *r = (Unk534c90Rec *)g_nuSoundUnk009e6db0 + i;
    NuStrLen(r->name);
    NuFileGetAppDirectory(appdir);
    sprintf(path, "%s%s", appdir, r->name);
    if (((Unk534c90Rec *)g_nuSoundUnk009e6db0 + i)->f0c < 0x1000)
      ((Unk5340f0Obj *)&g_nuSoundMgr)->FUN_005340f0(path, i);
  }
}
// GLOBAL: LEGOBATMAN 0x009e6de4
extern int g_nuSoundUnk009e6de4;
// GLOBAL: LEGOBATMAN 0x009e6e1c
extern Unk535df0If *g_nuSoundUnk009e6e1c;

struct Unk535df0Mgr {
  char pad0[0xc];
  struct {
    Unk535df0If *obj;
    char pad4[0x34 - 4];
  } a[0x40];
  Unk535df0Ent *ents;
  char pad_d10[0xd18 - 0xd10];
  Unk535df0If *d18;
  char pad_d1c[0xd80 - 0xd1c];
  Unk535df0If *d80;
  void Shutdown();
};

// STUB: LEGOBATMAN 0x00535df0
void Unk535df0Mgr::Shutdown() {
  NuSoundShutdown();
  for (int i = 0; i < 0x40; i++) {
    if (a[i].obj) {
      a[i].obj->vt->Release(a[i].obj);
      a[i].obj = 0;
    }
  }
  for (int i = 0; i < g_nuSoundUnk009e6de4; i++) {
    Unk535df0If *o = *(Unk535df0If **)((char *)ents + i * 0x40c);
    if (o) {
      Unk535df0Ent *e = &ents[i];
      e->obj->vt->Release(e->obj);
      ents[i].obj = 0;
    }
  }
  Unk535df0If *g = g_nuSoundUnk009e6e1c;
  if (g) {
    Unk535df0Vt *vt = g->vt;
    vt->Release(g);
    g_nuSoundUnk009e6e1c = 0;
  }
  if (d80) {
    d80->vt->Release(d80);
    d80 = 0;
  }
  if (d18) {
    d18->vt->Release(d18);
    d18 = 0;
  }
}

struct UnkNuSoundMgr3 {
  void Unk00535ec0();
};

struct UnkNuSoundMgr4 {
  void Unk00535f30();
};
struct Unk5360e0Vt {
  char pad[0x44];
  void(__stdcall *fn44)(void *self);
};
struct Unk5360e0If {
  Unk5360e0Vt *vt;
};

struct Unk535ec0Vt {
  void *pad0[2];
  void(__stdcall *fn8)(void *self);
  char pad1[0x3c];
  void(__stdcall *fn48)(void *self);
};
struct Unk535ec0Obj {
  Unk535ec0Vt *vt;
};
struct Unk535ec0Entry {
  Unk535ec0Obj *a;
  Unk535ec0Obj *b;
  char pad[0x2c];
};
struct Unk535ec0Mgr {
  char pad0[0xc];
  Unk535ec0Entry e[0x40];
  char pad1[0xd10 - 0xc - 0x40 * 0x34];
  int count;
};

// FUNCTION: LEGOBATMAN 0x00535ec0
void UnkNuSoundMgr3::Unk00535ec0() {
  Unk535ec0Mgr *m = (Unk535ec0Mgr *)this;
  Unk535ec0Entry *p = m->e;
  int i = 0x40;
  do {
    if (p->a) {
      if (p->b)
        p->b->vt->fn8(p->b);
      p->a->vt->fn48(p->a);
      p->a->vt->fn8(p->a);
      p->a = 0;
      p->b = 0;
      m->count--;
    }
    memset(p, 0, 0x34);
    p++;
  } while (--i != 0);
}

struct Unk535f30Vt {
  char pad0[8];
  void(__stdcall *rel)(void *);
  char pad0c[0xc];
  void(__stdcall *getvol)(void *, int *);
  char pad1c[8];
  void(__stdcall *getstatus)(void *, unsigned *);
  char pad28[0x48 - 0x28];
  void(__stdcall *stop)(void *);
};
struct Unk535f30If {
  Unk535f30Vt *vt;
};
struct Unk535f30Ent {
  Unk535f30If *a;
  Unk535f30If *b;
  char pad8[0x14 - 8];
  int f14;
  char f18;
  char f19;
  char pad1a[0x28 - 0x1a];
  int f28;
  int f2c;
  char pad30[4];
};
struct Unk535f30Mgr {
  char pad0[0xc];
  Unk535f30Ent e[0x40];
  char pad1[0xd10 - 0xc - 0x40 * 0x34];
  int count;
  void Unk00535f30();
  void Unk005348d0(int i);
};
extern int g_unk009e6e00;
extern int g_unk009e6e04;
extern int g_unk009e6e08;
extern float g_unk00adf688;
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);

// STUB: LEGOBATMAN 0x00535f30
void Unk535f30Mgr::Unk00535f30() {
  g_unk009e6e04 = 0;
  g_unk009e6e08 = 0;
  g_unk009e6e00 = GetTickCount() & 0x7fffffff;
  Unk535f30Ent *p = &e[0x20];
  for (int i = 0x20; i < 0x40; i++, p++) {
    Unk535f30If *o = p->a;
    if (o) {
      unsigned status;
      g_unk009e6e04++;
      o->vt->getstatus(o, &status);
      if (p->f14 && (status & 4)) {
        int d = g_unk009e6e00 - p->f28;
        if (d < 0)
          d -= 0x80000000;
        char c = d > p->f2c;
        p->f19 = c;
        if (c) {
          int vol = 0;
          p->a->vt->getvol(p->a, &vol);
          vol += FUN_0073c990((float)(g_unk00adf688 * -3500.0));
          if (vol < -7000)
            Unk005348d0(i);
          else
            NuSoundSetVolumeI((NuSoundVolIf *)p->a, vol);
        }
        p->f18 = 0;
      }
    }
  }
  Unk535f30Ent *q = &e[0];
  for (int i = 0x20; i != 0; i--, q++) {
    Unk535f30If *o = q->a;
    if (o) {
      unsigned status;
      g_unk009e6e08++;
      o->vt->getstatus(o, &status);
      if (!(status & 1)) {
        if (q->a) {
          if (q->b)
            q->b->vt->rel(q->b);
          q->a->vt->stop(q->a);
          q->a->vt->rel(q->a);
          q->a = 0;
          q->b = 0;
          count--;
        }
        memset(q, 0, 0x34);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005360e0
void FUN_005360e0() {
  if (g_nuSoundUnk009e6ddc) {
    if (g_nuSoundUnk009e6dd0 && g_nuSoundUnk009e6dd8)
      memcpy(g_nuSoundUnk009e6ddc, (void *)g_nuSoundUnk009e6dd0,
             g_nuSoundUnk009e6dd8 * 2);
    if (g_nuSoundThreadEvent)
      SetEvent(g_nuSoundThreadEvent);
    Unk5360e0If *g = (Unk5360e0If *)g_nuSoundUnk009e6e1c;
    if (g)
      g->vt->fn44(g);
    ((UnkNuSoundMgr4 *)&g_nuSoundMgr)->Unk00535f30();
  }
}

// FUNCTION: LEGOBATMAN 0x00536140
void NuSoundMgrUnk00536140() {
  g_nuSoundObjs[0]->Unk005398d0();
  g_nuSoundObjs[1]->Unk005398d0();
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
}

// 0x00536160 in the original; not annotated until tools/symbols/starts.txt has
// the address
void NuSoundMgrUnk00536160() {
  g_nuSoundObjs[0]->Unk005398d0();
  g_nuSoundObjs[1]->Unk005398d0();
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
}

// FUNCTION: LEGOBATMAN 0x00536180
void NuSoundMgrUnk00536180() {
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
}

struct UnkNuSoundObjSuspend {
  void FUN_00539a10();
};

extern void(__stdcall *g_nuSoundSleepFn)(int);

// FUNCTION: LEGOBATMAN 0x00536190
void NuSoundMgrStopAllWait(int wait) {
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
  if (wait) {
    NuSoundStopStereo(g_nuSoundUnk009e6de0);
    NuSoundStopStereo(g_unk0094eabc);
    void(__stdcall * sleepFn)(int) = g_nuSoundSleepFn;
    while (NuSoundGetStateUnk(g_nuSoundUnk009e6de0) ||
           NuSoundGetStateUnk(g_unk0094eabc)) {
      sleepFn(10);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00536210
void NuSoundSystemSuspend() {
  if (g_nuSoundInitialised) {
    ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
    ((UnkNuSoundObjSuspend *)g_nuSoundObjs[0])->FUN_00539a10();
    ((UnkNuSoundObjSuspend *)g_nuSoundObjs[1])->FUN_00539a10();
  }
}
