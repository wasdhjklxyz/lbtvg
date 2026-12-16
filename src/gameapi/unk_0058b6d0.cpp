#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "edtools/edref_unk.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00588d80
static void NuVecZeroInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00589050
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005890b0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00588c90
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00588cd0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00588d70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00588fd0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00588ff0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00589010
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00589030
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// gameapi/, file unknown (between terrain.c and rtleditor.cpp by link order).

// GLOBAL: LEGOBATMAN 0x0095e230
int g_unk_0095e230;

struct nulsthdr_s;
struct nulnkhdr_s;

// GLOBAL: LEGOBATMAN 0x00a37468
extern struct nulsthdr_s *rtl_dynamic_pool;
// GLOBAL: LEGOBATMAN 0x00a3746c
extern int rtl_dynamic_max;
// GLOBAL: LEGOBATMAN 0x00a37470
extern int rtl_dynamic_cnt;

struct nulnkhdr_s *NuLstGetByIdx(struct nulsthdr_s *list, int index);
void NuLstFree(struct nulnkhdr_s *node);

#include "../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc nu2api/numath/nuvec.h
typedef struct BURN_OUT { // size 0x24
  i32 active;             // 0x00
  NUVEC position;         // 0x04
  f32 threshold;          // 0x10
  f32 intensity;          // 0x14
  f32 flare;              // 0x18
  f32 radius;             // 0x1c
  f32 falloff;            // 0x20
} BURN_OUT;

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

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct BURN_SET {          // size 0x564
  BURN_PARAMETERS parameters;      // 0x000
  BURN_PARAMETERS parameters_copy; // 0x054
  i32 overshooting_up;             // 0x0a8
  i32 overshooting_down;           // 0x0ac
  i32 settling;                    // 0x0b0
  i32 snap_next;                   // 0x0b4
  f32 normal_rate;                 // 0x0b8
  f32 overshoot_rate;              // 0x0bc
  f32 overshoot_cutin;             // 0x0c0
  f32 overshoot_amount;            // 0x0c4
  f32 overbright_cap;              // 0x0c8
  f32 overdark_cap;                // 0x0cc
  BURN_OUT burnouts[32];           // 0x0d0
  i32 active_count;                // 0x550
  i32 selected_index;              // 0x554
  f32 default_radius;              // 0x558
  f32 default_falloff;             // 0x55c
  i32 loaded;                      // 0x560
} BURN_SET;

struct FOGV3 {
  f32 x, y, z;
};
struct RTL_FOG_VIEW {
  u8 pad00[8];
  union {
    u8 colour_bytes[4]; // 0x08
    u32 colour;
  };
  i32 low_quality_density; // 0x0c
  union {
    u8 low_quality_colour_bytes[4]; // 0x10
    u32 low_quality_colour;
  };
  u8 pad14[4];
  u8 depth_of_field_fstop; // 0x18
  u8 pad19[7];
  FOGV3 position; // 0x20
};

struct EdRefFog : EdRef {
  virtual void *GetMemberObject(void *object);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

struct V3I {
  f32 x, y, z;
};
struct RTL_LIGHT_VIEW {
  V3I position;
  V3I direction;
  char pad18[0x24];
  f32 inner_radius;
  f32 outer_radius;
  char pad44[0x14];
  u8 type;
  u8 flag_disabled : 1;
  u8 flag_shadow : 1;
  u8 flag_specular : 1;
  u8 flag_extra : 1;
  char pad5a[4];
  i16 association_mask;
  i16 exclusion_mask;
  char pad62[6];
  u16 user_id;
  char pad6a[0xe];
  u8 group_id;
  char pad79[2];
  i8 modifier;
};

struct EdRefRTL : EdRef {
  virtual void *GetMemberObject(void *object);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

struct Unk005893f0 {
  void Fn(i32 a);
};

#include <string.h>

struct Unk00589130 {
  char pad[0x240];
  unsigned *cur;
  unsigned *end;
  unsigned last;
  int used;
  int remain;
  char *Alloc(unsigned size, unsigned align, int clear);
};

// FUNCTION: LEGOBATMAN 0x00589130
char *Unk00589130::Alloc(unsigned size, unsigned align, int clear) {
  char *p = 0;
  if (size < *end - *cur) {
    *cur = (*cur + align - 1) & ~(align - 1);
    p = (char *)*cur;
    *cur += size;
    if (clear) {
      memset(p, 0, size);
    }
    used += size;
    remain -= size;
    last = *cur;
  }
  return p;
}

struct Flag254View : Unk00589130 {
  int GetBit();
  int GetBit2();
  char *Unk589130Pad(int n, unsigned align, int clear);
};

extern "C" void NuMemCpy(void *destination, const void *source, u32 count);

// STUB: LEGOBATMAN 0x005891b0
char *Flag254View::Unk589130Pad(int n, unsigned align, int clear) {
  int m = n - 1;
  int a = ((m <= 0) - 1) & m;
  int total = (GetBit2() + ((a / 32) + 1) * 16) * 2 + GetBit();
  char *p = Alloc(total, align, clear);
  NuMemCpy(p + GetBit(), "BAADFOODBAADFOOD", GetBit2());
  NuMemCpy(p + total - GetBit2(), "BAADFOODBAADFOOD", GetBit2());
  return p + GetBit2() + GetBit();
}

struct ChainNodeB {
  ChainNodeB *next;
};
struct ChainOwnerB {
  i32 count;
  i32 peak;
  i32 flag8;
  char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
  char *Fn590df0(i32 size);
  void Fn591f90(i32 n);
  void Link(char *arg, u32 mask, i32 val, i32 set);
  i32 bucket_count[0x8b];
  char pad238[0x20];
  ChainNodeB *bucket[0x8b];
  void Unlink(char *arg, i32 unused);
  i32 Fn590ca0(ChainNodeB *node, i32 size);
  void Release(ChainNodeB *node, i32 size, char keep);
};

struct ChainOwner2;

// FUNCTION: LEGOBATMAN 0x00589260
char *ChainOwnerB::Alloc(i32 size, i32 clear, i32 a3, i32 a4) {
  i32 m = size - 1;
  i32 a = ((m <= 0) - 1) & m;
  i32 rounded = ((a / 32) + 1) * 32;
  m = rounded - 1;
  a = ((m <= 0) - 1) & m;
  i32 idx = a / 32;
  char *node;
  if (idx < 0x8b && (node = (char *)bucket[idx]) != 0) {
    bucket[idx] = ((ChainNodeB *)node)->next;
    count--;
    bucket_count[idx]--;
  } else {
    node = 0;
    if (flag8 != 0 && rounded <= peak) {
      node = Fn590df0(rounded);
    }
  }
  if (node == 0) {
    node = ((Flag254View *)this)->Unk589130Pad(rounded, 16, 1);
    Fn591f90(count);
  }
  if (node != 0) {
    Link(node, rounded, a3, a4);
    if (clear != 0) {
      memset(node, 0, rounded);
    }
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x00589330
void ChainOwnerB::Release(ChainNodeB *node, i32 size, char keep) {
  if (node == NULL)
    return;
  i32 m = size - 1;
  i32 a = ((m <= 0) - 1) & m;
  i32 rounded = ((a / 32) + 1) * 32;
  m = rounded - 1;
  a = ((m <= 0) - 1) & m;
  i32 idx = a / 32;
  Unlink((char *)node, rounded);
  if (idx < 0x8b && keep == 0) {
    node->next = bucket[idx];
    bucket[idx] = node;
    count++;
    bucket_count[idx]++;
    return;
  }
  i32 r = Fn590ca0(node, rounded);
  if (r > peak)
    peak = r;
}

// FUNCTION: LEGOBATMAN 0x005893f0
void Unk005893f0::Fn(i32 a) {}

// FUNCTION: LEGOBATMAN 0x00589400
void __stdcall Unk_00589400(i32 a) {}

// FUNCTION: LEGOBATMAN 0x00589410
void __stdcall Unk_00589410(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589420
i32 __stdcall Unk_00589420(i32 a) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589430
i32 __stdcall Unk_00589430(i32 a, i32 b, i32 c) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589440
void __stdcall Unk_00589440(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589450
void __stdcall Unk_00589450(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589460
void __stdcall Unk_00589460(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589470
void Unk_00589470(void) {}

// FUNCTION: LEGOBATMAN 0x00589480
void Unk_00589480(void) {}

// FUNCTION: LEGOBATMAN 0x00589490
void Unk_00589490(void) {}

// FUNCTION: LEGOBATMAN 0x005894a0
void Unk_005894a0(void) {}

// FUNCTION: LEGOBATMAN 0x005894b0
void __stdcall Unk_005894b0(i32 a) {}

// FUNCTION: LEGOBATMAN 0x005894c0
void __stdcall Unk_005894c0(i32 a) {}

// FUNCTION: LEGOBATMAN 0x005894d0
void __stdcall Unk_005894d0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x005894e0
void __stdcall Unk_005894e0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x005894f0
void __stdcall Unk_005894f0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589500
void Unk_00589500(void) {}

// FUNCTION: LEGOBATMAN 0x00589510
void Unk_00589510(void) {}

// FUNCTION: LEGOBATMAN 0x00589520
void __stdcall Unk_00589520(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589530
i32 __stdcall Unk_00589530(i32 a) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589540
void Unk_00589540(void) {}

struct ChainNode {
  ChainNode *next;
};
struct ChainOwner {
  i32 count;
  char pad4[0xc];
  i32 count2;
  char pad14[0x248];
  ChainNode *head;
  void Unlink(char *arg, i32 unused);
};
extern ChainOwner *g_chain_owner;

// STUB: LEGOBATMAN 0x00589590
void ChainPush(ChainNode *node) {
  ChainOwner *owner = g_chain_owner;
  if (node) {
    owner->Unlink((char *)node, 0x40);
    node->next = owner->head;
    owner->head = node;
    owner->count++;
    owner->count2++;
  }
}

#include <string.h>
extern void *g_unk_vtbl_008680e4[];
struct Unk00589670 {
  void **vtbl;
  i32 f4;
  i32 f8;
  char data[0x80];
  Unk00589670 *Init();
};

// FUNCTION: LEGOBATMAN 0x00589670
Unk00589670 *Unk00589670::Init() {
  f4 = 0;
  vtbl = g_unk_vtbl_008680e4;
  memset(data, 0, 0x80);
  return this;
}

// FUNCTION: LEGOBATMAN 0x005896a0
void Unk_005896a0(void) {}

// FUNCTION: LEGOBATMAN 0x00589720
void EdRefRTL::SetMemberData(void *object, i32 requested_type, void *data, i32,
                             i16 *) {
  RTL_LIGHT_VIEW *light = static_cast<RTL_LIGHT_VIEW *>(object);
  f32 radius;
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000003: {
    f32 *matrix = static_cast<f32 *>(data);
    light->position = *reinterpret_cast<V3I *>(matrix + 12);
    light->direction = *reinterpret_cast<V3I *>(matrix + 8);
    break;
  }
  case 0x80000004:
    light->type = *static_cast<u8 *>(data);
    break;
  case 0x80000005:
    light->flag_disabled = *static_cast<u8 *>(data);
    break;
  case 0x80000006:
    light->flag_shadow = *static_cast<u8 *>(data);
    break;
  case 0x80000007:
    light->flag_specular = *static_cast<u8 *>(data);
    break;
  case 0x80000008:
    light->flag_extra = *static_cast<u8 *>(data);
    if (*static_cast<i32 *>(data) != 0) {
      light->flag_specular = 1;
    }
    break;
  case 0x80000009:
    if (*static_cast<f32 *>(data) < static_cast<f64>(0.1f)) {
      *static_cast<f32 *>(data) = 0.1f;
    }
    radius = *static_cast<f32 *>(data);
    light->inner_radius = radius;
    if (light->outer_radius < radius) {
      light->outer_radius = radius;
    }
    break;
  case 0x8000000a:
    if (*static_cast<f32 *>(data) < static_cast<f64>(0.1f)) {
      *static_cast<f32 *>(data) = 0.1f;
    }
    radius = *static_cast<f32 *>(data);
    light->outer_radius = radius;
    if (light->inner_radius > radius) {
      light->inner_radius = radius;
    }
    break;
  case 0x8000000b:
    light->association_mask = *static_cast<i16 *>(data);
    light->exclusion_mask &= ~light->association_mask;
    break;
  case 0x8000000c:
    light->exclusion_mask = *static_cast<i16 *>(data);
    light->association_mask &= ~light->exclusion_mask;
    break;
  case 0x8000000d:
    light->user_id = *static_cast<u16 *>(data);
    break;
  case 0x8000000e:
    light->group_id = *static_cast<u8 *>(data);
    break;
  case 0x8000000f:
    light->modifier = *static_cast<i8 *>(data);
    break;
  }
}

struct Counter0058a240 {
  i32 pad0[3];
  char *tables[0x20];

  i32 Count(void);
  char *FindNext(char *prev);
};

struct ChainOwner3 : ChainOwner {
  i32 Measure(char *arg, i32 n);
  void Drop(char *t) {
    Unlink(t, 0x6fc0);
    i32 r = Measure(t, 0x6fc0);
    if (r > *(i32 *)((char *)this + 4)) {
      *(i32 *)((char *)this + 4) = r;
    }
  }
};

struct Counter0058a1e0 : Counter0058a240 {
  void Release();
};

// FUNCTION: LEGOBATMAN 0x0058a1e0
void Counter0058a1e0::Release() {
  char **p = tables;
  i32 i = 0x20;
  do {
    char *t = *p;
    if (t) {
      ((ChainOwner3 *)g_chain_owner)->Drop(t);
      *p = 0;
    }
    p++;
  } while (--i != 0);
}

// FUNCTION: LEGOBATMAN 0x0058a240
i32 Counter0058a240::Count(void) {
  i32 n = 0;
  for (i32 i = 0; i < 0x20; i++) {
    char *p = tables[i];
    if (p) {
      p += 0xe8;
      for (i32 j = 0; j < 0x80; j++) {
        if (p[-0x8c])
          n++;
        p += 0x8c;
      }
    }
  }
  return n;
}

// STUB: LEGOBATMAN 0x0058a2b0
char *Counter0058a240::FindNext(char *prev) {
  if (!prev) {
    for (i32 i = 0; i < 0x20; i++) {
      char *t = tables[i];
      if (t) {
        for (i32 j = 0; j < 0x80; j++) {
          if (t[0x5c + j * 0x8c])
            return t + j * 0x8c + 4;
        }
      }
    }
    return 0;
  }
  i32 i = *(signed char *)(prev + 0x80);
  if (!tables[i])
    return 0;
  char *t = tables[i];
  if (!t)
    return 0;
  char **p = &tables[i];
  t = *p;
  if (!t)
    return 0;
  i32 j = (prev - t - 4) / 0x8c + 1;
  for (; i < 0x20; i++, p++, j = 0) {
    t = *p;
    if (t) {
      for (; j < 0x80; j++) {
        if (t[0x5c + j * 0x8c])
          return t + j * 0x8c + 4;
      }
    }
  }
  return 0;
}

struct Unk0079dac0Obj {
  void FUN_0079dac0(void *a, char *b, i32 c, i32 d);
};
extern Unk0079dac0Obj g_unk009a92f0;
extern char g_unk0095e41c[];
extern char g_unk0095e390[];

struct Counter0058a390 {
  i32 pad0[3];
  char *tables[0x20];
  void Flush(i32 pi);
};

// FUNCTION: LEGOBATMAN 0x0058a390
void Counter0058a390::Flush(i32 pi) {
  char *p = tables[pi];
  if (p != 0) {
    i32 j = 0;
    char *a = p + 4;
    i32 *b = (i32 *)(p + 0x5c);
    for (; j < 0x80; j++, b = (i32 *)((char *)b + 0x8c), a += 0x8c) {
      if (*(char *)b != 0) {
        g_unk009a92f0.FUN_0079dac0(g_unk0095e390, a, 0, 0);
        j--;
        b = (i32 *)((char *)b - 0x8c);
        a -= 0x8c;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0058a3f0
void __stdcall Unk_0058a3f0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x0058a400
void __stdcall Unk_0058a400(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x0058a410
void Unk_0058a410(void) {}

// FUNCTION: LEGOBATMAN 0x0058a420
void Unk_0058a420(void) {}

// FUNCTION: LEGOBATMAN 0x0058a470
void EdRefFog::GetMemberData(void *object, i32 requested_type, void *data,
                             i32) {
  RTL_FOG_VIEW *fog = static_cast<RTL_FOG_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000002:
    sprintf(static_cast<char *>(data), "Fog%d", ((i32)fog >> 6) & 0xfff);
    break;
  case 0x80000003: {
    f32 *colour = static_cast<f32 *>(data);
    u8 *bytes = fog->colour_bytes;
    f32 channel;
    channel = bytes[0];
    colour[0] = channel * (1.0f / 255.0f);
    channel = bytes[1];
    colour[1] = channel * (1.0f / 255.0f);
    channel = bytes[2];
    colour[2] = channel * (1.0f / 255.0f);
    break;
  }
  case 0x80000004:
    *static_cast<f32 *>(data) = fog->colour_bytes[3] * (1.0f / 128.0f);
    break;
  case 0x80000005: {
    f32 *colour = static_cast<f32 *>(data);
    u8 *bytes = fog->low_quality_colour_bytes;
    f32 channel;
    channel = bytes[0];
    colour[0] = channel * (1.0f / 255.0f);
    channel = bytes[1];
    colour[1] = channel * (1.0f / 255.0f);
    channel = bytes[2];
    colour[2] = channel * (1.0f / 255.0f);
    break;
  }
  case 0x80000006:
    *static_cast<f32 *>(data) =
        fog->low_quality_colour_bytes[3] * (1.0f / 128.0f);
    break;
  case 0x80000007:
    *static_cast<f32 *>(data) = fog->low_quality_density * (1.0f / 128.0f);
    break;
  case 0x80000008:
    *static_cast<f32 *>(data) = fog->depth_of_field_fstop * 0.1f;
    break;
  case 0x80000009: {
    *static_cast<FOGV3 *>(data) = fog->position;
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x0058a5f0
void EdRefFog::SetMemberData(void *object, i32 requested_type, void *data, i32,
                             i16 *) {
  RTL_FOG_VIEW *fog = static_cast<RTL_FOG_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000003: {
    f32 *colour = static_cast<f32 *>(data);
    fog->colour = (fog->colour & 0xff000000) |
                  (((static_cast<u32>(colour[2] * 255.0f) & 0xff) << 8 |
                    (static_cast<u32>(colour[1] * 255.0f) & 0xff))
                   << 8) |
                  (static_cast<u32>(colour[0] * 255.0f) & 0xff);
    break;
  }
  case 0x80000004:
    fog->colour_bytes[3] = 0;
    fog->colour |= static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
    break;
  case 0x80000005: {
    f32 *colour = static_cast<f32 *>(data);
    fog->low_quality_colour =
        (fog->low_quality_colour & 0xff000000) |
        (((static_cast<u32>(colour[2] * 255.0f) & 0xff) << 8 |
          (static_cast<u32>(colour[1] * 255.0f) & 0xff))
         << 8) |
        (static_cast<u32>(colour[0] * 255.0f) & 0xff);
    break;
  }
  case 0x80000006:
    fog->low_quality_colour_bytes[3] = 0;
    fog->low_quality_colour |=
        static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
    break;
  case 0x80000007:
    fog->low_quality_density =
        static_cast<i32>(*static_cast<f32 *>(data) * 128.0f);
    break;
  case 0x80000008:
    fog->depth_of_field_fstop =
        static_cast<u8>(*static_cast<f32 *>(data) * 10.0f);
    break;
  case 0x80000009:
    fog->position = *static_cast<FOGV3 *>(data);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0058adb0
void Unk_0058adb0(void) {}

extern char *g_unk0095e39c[32];

// FUNCTION: LEGOBATMAN 0x0058adc0
i32 FUN_0058adc0(void) {
  i32 n = 0;
  i32 i;
  for (i = 0; i < 32; i++) {
    char *p = g_unk0095e39c[i];
    if (p != 0) {
      i32 j;
      char *q = p + 0x4664;
      for (j = 0; j < 32; j++) {
        if (*(i32 *)(q - 0x4c) != 0)
          n++;
        q += 0x4c;
      }
    }
  }
  return n;
}

// STUB: LEGOBATMAN 0x0058ae20
char *__stdcall FUN_0058ae20(char *item) {
  i32 i;
  i32 j;
  if (item == 0) {
    for (i = 0; i < 32; i++) {
      char *p = g_unk0095e39c[i];
      if (p != 0) {
        for (j = 0; j < 32; j++) {
          if (*(i32 *)(p + 0x4618 + j * 0x4c) != 0)
            return p + 0x4604 + j * 0x4c;
        }
      }
    }
    return 0;
  }
  {
    i32 pi = item[0x38];
    char *p;
    if (g_unk0095e39c[pi] == 0)
      return 0;
    p = g_unk0095e39c[pi];
    if (p == 0)
      return 0;
    j = (item - p - 0x4604) / 0x4c + 1;
    if (pi >= 32)
      return 0;
    {
      char **pp = &g_unk0095e39c[pi];
      do {
        p = *pp;
        if (p != 0) {
          for (; j < 32; j++) {
            if (*(i32 *)(p + 0x4618 + j * 0x4c) != 0)
              return p + 0x4604 + j * 0x4c;
          }
        }
        pp++;
      } while (pp < &g_unk0095e39c[32]);
    }
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0058af00
void __stdcall FUN_0058af00(i32 pi) {
  char *p = g_unk0095e39c[pi];
  if (p != 0) {
    i32 j = 0;
    char *a = p + 0x4604;
    i32 *b = (i32 *)(p + 0x4618);
    for (; j < 32; j++, b = (i32 *)((char *)b + 0x4c), a += 0x4c) {
      if (*b != 0) {
        g_unk009a92f0.FUN_0079dac0(g_unk0095e41c, a, 0, 0);
        j--;
        b = (i32 *)((char *)b - 0x4c);
        a -= 0x4c;
      }
    }
  }
}

// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058af60
void edrtlInitBurnset(BURN_SET *set) {
  i32 i;
  set->parameters.enabled = 1;
  set->parameters.start_angle = 0.0f;
  set->parameters.min_intensity = 0.0f;
  set->parameters.end_angle = 180.0f;
  set->parameters.max_intensity = 1.0f;
  set->parameters.intensity = 0.0f;
  set->parameters.intensity_mode = 0;
  set->parameters.dispersion = 0.0f;
  set->parameters.fragment_glow = 4.0f;
  set->parameters.threshold = 0.0f;
  set->parameters.source_available = 0;
  set->parameters.source_direction_x = 0.577f;
  set->parameters.source_direction_y = 0.577f;
  set->parameters.source_direction_z = 0.577f;
  set->parameters.source_inner_radius = 0.0f;
  set->parameters.source_inner_intensity = 1.0f;
  set->parameters.source_outer_radius = 180.0f;
  set->parameters.source_outer_intensity = 0.0f;
  set->parameters.source_falloff_power = 1.0f;
  set->parameters.source_fade_start = 0.0f;
  set->parameters.source_fade_end = 0.0f;
  set->parameters_copy = set->parameters;
  set->overshooting_up = 0;
  set->overshooting_down = 0;
  set->settling = 0;
  set->snap_next = 1;
  set->normal_rate = 1.0f;
  set->overshoot_rate = 4.0f;
  set->overshoot_cutin = 0.2f;
  set->overshoot_amount = 0.5f;
  set->overbright_cap = 1.9f;
  set->overdark_cap = 0.0f;
  set->active_count = 0;
  set->selected_index = -1;
  set->default_radius = 1.0f;
  set->default_falloff = 0.2f;
  set->loaded = 0;
  for (i = 0; i < 32; ++i) {
    set->burnouts[i].active = 0;
  }
}

struct RtlDynLightUnk {
  f32 px, py, pz;
  f32 dx, dy, dz;
  char pad0[0x24 - 0x18];
  f32 c0, c1, c2;
  f32 s0, s1, s2;
  f32 inner, outer;
  f32 p0, p1, p2, p3;
  f32 phase;
  u8 type;
  u8 flags;
  i16 pitch;
  i16 yaw;
  i16 assoc;
  i16 excl;
  f32 blend;
  char pad1[2];
  i16 uid;
  f32 intensity;
  char pad2[0x79 - 0x70];
  i8 prev;
  i8 next;
  u8 modifier;
  void *chain;
  char pad3[0x82 - 0x80];
  i16 w82;
  f32 f84;
  i16 w88;
};
extern u16 rtl_uid_unk;
struct nulstnode_s;
nulstnode_s *NuLstAllocTail(struct nulsthdr_s *list);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

// STUB: LEGOBATMAN 0x0058b120
int RtlDynamicAllocUnk(void) {
  RtlDynLightUnk *light;
  u16 uid;
  if (rtl_dynamic_pool == 0) {
    return -1;
  }
  light = (RtlDynLightUnk *)NuLstAllocTail(rtl_dynamic_pool);
  if (light != 0) {
    light->px = light->py = light->pz = 0.0f;
    light->inner = 1.0f;
    light->outer = 2.0f;
    light->c0 = 1.0f;
    light->c1 = 1.0f;
    light->c2 = 1.0f;
    light->s0 = 0.5f;
    light->s1 = 0.5f;
    light->s2 = 0.5f;
    light->type = 2;
    light->flags &= 0xfe;
    light->assoc = 0;
    light->excl = 0;
    light->p0 = 0.1f;
    light->p1 = 0.1f;
    light->p2 = 0.1f;
    light->p3 = 0.1f;
    light->phase = 0.0f;
    light->pitch = 0;
    light->yaw = 0;
    light->dx = 0.0f;
    light->dy = 0.0f;
    light->dz = 1.0f;
    light->blend = 0.0f;
    light->intensity = 1.0f;
    light->f84 = 0.0f;
    light->next = -1;
    light->prev = -1;
    light->modifier = 0;
    light->chain = 0;
    light->w82 = 0;
    light->w88 = 0;
    NuVecRotateX((NUVEC *)&light->dx, (NUVEC *)&light->dx, light->pitch);
    NuVecRotateY((NUVEC *)&light->dx, (NUVEC *)&light->dx, light->yaw);
    uid = rtl_uid_unk;
    light->uid = uid;
    uid = uid + 1;
    rtl_uid_unk = uid;
    if (uid == 0) {
      rtl_uid_unk = 1;
    }
    ++rtl_dynamic_cnt;
    return ((u16 *)light)[-2];
  }
  return -1;
}

// from saga legoapi/render/core/rtl.c
// FUNCTION: LEGOBATMAN 0x0058b230
extern "C" void rtlDynamicFree(int id) {
  if (rtl_dynamic_pool != 0 && id >= 0 && id < rtl_dynamic_max) {
    struct nulnkhdr_s *light = NuLstGetByIdx(rtl_dynamic_pool, id);
    if (light != 0) {
      NuLstFree(light);
      --rtl_dynamic_cnt;
    }
  }
}

#include <stddef.h>

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_LIGHT { // size 0x8c
  NUVEC position;          // 0x00
  NUVEC direction;         // 0x0c
  NUVEC ambient;           // 0x18
  NUVEC colour;            // 0x24
  NUVEC secondary_colour;  // 0x30
  f32 inner_radius;        // 0x3c
  f32 outer_radius;        // 0x40
  f32 parameters[4];       // 0x44
  f32 phase_timer;         // 0x54
  u8 type;                 // 0x58

  union { // size 0x1
    u8 flags;

    struct {                 // size 0x1
      u8 disabled : 1;       // 0x59:0
      u8 cast_shadow : 1;    // 0x59:1
      u8 has_specular : 1;   // 0x59:2
      u8 reserved_flags : 5; // 0x59:3
    };
  }; // 0x59

  i16 pitch;                      // 0x5a
  i16 yaw;                        // 0x5c
  i16 association_mask;           // 0x5e
  i16 exclusion_mask;             // 0x60
  u8 unknown_62[2];               // 0x62
  f32 blend_period;               // 0x64
  u16 user_id;                    // 0x68
  i16 uid;                        // 0x6a
  f32 intensity;                  // 0x6c
  f32 blend_rate;                 // 0x70
  f32 blend;                      // 0x74
  u8 group_id;                    // 0x78
  i8 next_index;                  // 0x79
  i8 previous_index;              // 0x7a
  i8 modifier;                    // 0x7b
  struct RTL_LIGHT *chain_lights; // 0x7c
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x80
  u8 unknown_82[10];                                         // 0x82
} RTL_LIGHT;

struct RtlDirectionEntry;
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id);
// FUNCTION: LEGOBATMAN 0x0058b270
i32 rtlDynamicAllocTemplate(char *set, i32 user_id) {
  i32 template_id;
  i32 id;
  RTL_LIGHT *light;
  template_id = rtlFindByUserId((RtlDirectionEntry *)set, user_id);
  if (template_id >= 0) {
    id = RtlDynamicAllocUnk();
    if (id >= 0) {
      light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
      *light = ((RTL_LIGHT *)(set + 4))[template_id];
      return id;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0058b2d0
i32 rtlDynamicSetType(i32 id, i32 type) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  if ((u32)(type - 1) <= 8) {
    light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
    if (light != NULL) {
      light->type = (u8)type;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058b320
i32 rtlDynamicSetPos(i32 id, NUVEC *position) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL && position != NULL) {
    light->position = *position;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b3c0
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL) {
    light->inner_radius = inner;
    light->outer_radius = inner > outer ? inner : outer;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b430
i32 rtlDynamicSetColours(i32 id, NUVEC *colour, NUVEC *secondary) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light == NULL || (colour == NULL && secondary == NULL)) {
    return 0;
  }
  if (colour != NULL) {
    light->colour = *colour;
  }
  if (secondary != NULL) {
    light->secondary_colour = *secondary;
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b4a0
i32 rtlDynamicEnable(i32 id, i32 enabled) {
  RTL_LIGHT *light;
  i32 previous;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL) {
    previous = !light->disabled;
    light->disabled = enabled == 0;
    return previous;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b4f0
i32 rtlDynamicSetDirection(i32 id, NUVEC *direction) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL && direction != NULL) {
    light->direction = *direction;
    return 1;
  }
  return 0;
}

// Called with 0/1 around level loading; returns the previous value.
// FUNCTION: LEGOBATMAN 0x0058b6d0
int SetUnk0095e230(int value) {
  int old = g_unk_0095e230;
  g_unk_0095e230 = value;
  return old;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00589010(f32 *v) { NuVecAddInline(v, v + 4, v + 8); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005890b0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct rtl_fog_migration_s { // size 0x4c
  f32 start;                         // 0x00
  f32 end;                           // 0x04

  union { // size 0x4
    u32 colour;
    u8 colour_bytes[4]; /* r, g, b and the fog alpha (against 128) */
  }; // 0x08

  i32 low_quality_density; // 0x0c

  union { // size 0x4
    u32 low_quality_colour;
    u8 low_quality_colour_bytes[4]; /* r, g, b and the haze density (against
                                       128) */
  }; // 0x10

  i32 type;                // 0x14
  u8 depth_of_field_fstop; // 0x18
  u8 unknown_19[3];        // 0x19
  f32 radius;              // 0x1c
  NUVEC position;          // 0x20
  f32 density;             // 0x2c
  f32 start_psp;           // 0x30
  f32 end_psp;             // 0x34
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x38
  u8 unknown_3a[2];                                          // 0x3a
  f32 density_wii;                                           // 0x3c
  u8 unknown_40[0xc];                                        // 0x40
} RTL_FOG_MIGRATION;

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_SET { // size 0x4f84
  u32 header;            // 0x0000

  union { // size 0x4600
    RTL_LIGHT lights[128];

    /* Version 2 and 3 files kept their fog table in the light slots from 64
     * onwards. */
    struct {                            // size 0x2c80
      RTL_LIGHT low_lights[64];         // 0x0004
      RTL_FOG_MIGRATION legacy_fog[32]; // 0x2304
    };
  }; // 0x0004

  RTL_FOG_MIGRATION fog[32]; // 0x4604
} RTL_SET;

extern RTL_SET *curr_set;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

typedef struct nulnkhdr_s { // size 0x10
  struct nulsthdr_s *owner; // 0x0
  struct nulnkhdr_s *next;  // 0x4
  struct nulnkhdr_s *prev;  // 0x8
  u16 id;                   // 0xc
  u16 is_used : 1;          // 0xe:0
} NULNKHDR;

struct nulsthdr_s {       // size 0x20
  NULNKHDR *free;         // 0x00
  NULNKHDR *free_tail;    // 0x04
  NULNKHDR *head;         // 0x08
  NULNKHDR *tail;         // 0x0c
  u16 element_count;      // 0x10
  u16 element_size;       // 0x12
  u16 element_size_total; // 0x14
  i16 used_count;         // 0x16
  u32 safe_thread;        // 0x18
  u16 padding[2];         // 0x1c
};
typedef struct nulsthdr_s NULSTHDR;

NULNKHDR *NuLstGetNext(NULSTHDR *list, NULNKHDR *node);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b6e0
i32 rtlResetDynamic(void) {
  if (rtl_dynamic_pool != NULL) {
    NULNKHDR *entry = NuLstGetNext(rtl_dynamic_pool, NULL);
    while (entry != NULL) {
      NULNKHDR *next = NuLstGetNext(rtl_dynamic_pool, entry);
      NuLstFree(entry);
      entry = next;
    }
    rtl_dynamic_cnt = 0;
  }
  return rtl_dynamic_max;
}

// FUNCTION: LEGOBATMAN 0x0058b730
// from saga-pc gameapi/rtl.cpp
i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights) {
  rtl_dynamic_pool = (struct nulsthdr_s *)NuLstCreateBuff(
      max_lights, sizeof(RTL_LIGHT), buffer, end, 0x10);
  rtl_dynamic_max = max_lights;
  rtl_dynamic_cnt = 0;
  return max_lights;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b770
RTL_LIGHT *rtlAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 128; ++i) {
      if (curr_set->lights[i].type == 0) {
        return &curr_set->lights[i];
      }
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b7b0
void rtlFree(RTL_LIGHT *light) {
  i32 index;
  RTL_LIGHT *entry;
  RTL_LIGHT *next;
  if (light->next_index != -1 && light->previous_index == -1) {
    while (light->next_index != -1) {
      rtlFree(&curr_set->lights[light->next_index]);
    }
  }
  if (light->previous_index != -1) {
    curr_set->lights[light->previous_index].next_index = light->next_index;
    if (light->next_index != -1) {
      curr_set->lights[light->next_index].previous_index =
          light->previous_index;
    }
  }
  index = light - curr_set->lights;
  for (entry = curr_set->lights; entry < &curr_set->lights[128]; ++entry) {
    if (entry->next_index >= index) {
      --entry->next_index;
    }
    if (entry->previous_index >= index) {
      --entry->previous_index;
    }
  }
  next = light + 1;
  while (light < &curr_set->lights[128] && light->type != 0) {
    *light = *next;
    ++light;
    ++next;
  }
  --light;
  light->type = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b940
RTL_FOG_MIGRATION *fogAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 32; ++i) {
      if (curr_set->fog[i].type == 0) {
        return &curr_set->fog[i];
      }
    }
  }
  return NULL;
}

extern i32 modifier_cnt;

extern char **modifier_names;

extern f32 *modifiers;

typedef struct RTL_DATA {                  // size 0x144
  struct RTL_LIGHT *directional_lights[3]; // 0x000
  f32 directional_strengths[3];            // 0x00c
  struct RTL_LIGHT *ambient_lights[3];     // 0x018
  f32 ambient_strengths[3];                // 0x024
  struct RTL_LIGHT *anti_lights[3];        // 0x030
  f32 anti_strengths[3];                   // 0x03c
  i32 anti_light_count;                    // 0x048
  struct RTL_LIGHT *cached_light;          // 0x04c
  NUVEC shadow_direction;                  // 0x050
  f32 cached_value;                        // 0x05c
  NUVEC previous_shadow_direction;         // 0x060
  f32 previous_shadow_value;               // 0x06c
  f32 shadow_blend;                        // 0x070
  u16 cached_light_uid;                    // 0x074
  u16 unknown_76;                          // 0x076
  NUVEC intensity_vectors[3];              // 0x078
  NUVEC direction[3];                      // 0x09c
  NUVEC ambient;                           // 0x0c0
  u32 unknown_cc[0x15];                    // 0x0cc
  f32 light_scale;                         // 0x120
  NUVEC blended_shadow_direction;          // 0x124
  f32 blended_shadow_value;                // 0x130
  NUVEC specular_direction;                // 0x134
  f32 specular_value;                      // 0x140
} RTL_DATA;

struct Unk0058b970Elem {
  char d[0x4c];
};
struct Unk0058b970Owner {
  char pad[0x4f84];
};
extern Unk0058b970Owner *g_unk00a37420;

// FUNCTION: LEGOBATMAN 0x0058b970
void FUN_0058b970(Unk0058b970Elem *e) {
  *(i32 *)(e->d + 0x14) = 0;
  Unk0058b970Elem *n = e + 1;
  while (n < (Unk0058b970Elem *)((char *)g_unk00a37420 + 0x4f84)) {
    *e = *n;
    n++;
    e++;
  }
  memset(e, 0, 0x4c);
}

struct Unk58bf70Vec {
  f32 x, y, z;
};
extern Unk58bf70Vec g_unk009695f8;

// STUB: LEGOBATMAN 0x0058bf70
void FUN_0058bf70(char *o, i32 flag) {
  Unk58bf70Vec zero;
  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
#define F(off) (*(f32 *)(o + (off)))
#define I(off) (*(i32 *)(o + (off)))
  I(0x0) = 0;
  F(0xc) = 0.0f;
  I(0x4) = 0;
  F(0x10) = 0.0f;
  I(0x8) = 0;
  F(0x14) = 0.0f;
  F(0x24) = 0.0f;
  I(0x18) = 0;
  F(0x28) = 0.0f;
  I(0x1c) = 0;
  F(0x2c) = 0.0f;
  I(0x20) = 0;
  I(0x48) = 0;
  F(0x60) = 0.0f;
  F(0x64) = 0.0f;
  I(0x4c) = 0;
  F(0x68) = 0.0f;
  I(0x50) = 0;
  F(0x6c) = 0.0f;
  I(0x54) = 0;
  F(0x70) = 0.0f;
  I(0x58) = 0;
  I(0x5c) = 0;
  I(0x74) = 0;
  F(0x7c) = 0.0f;
  I(0x78) = 0;
  F(0x2c8) = 1.0f;
  I(0x80) = 0;
  (*(Unk58bf70Vec *)(o + 0xf8)) = zero;
  (*(Unk58bf70Vec *)(o + 0xb0)) = zero;
  (*(Unk58bf70Vec *)(o + 0xd4)) = g_unk009695f8;
  (*(Unk58bf70Vec *)(o + 0xbc)) = zero;
  (*(Unk58bf70Vec *)(o + 0xe0)) = g_unk009695f8;
  (*(Unk58bf70Vec *)(o + 0xc8)) = zero;
  (*(Unk58bf70Vec *)(o + 0xe8)) = g_unk009695f8;
  (*(Unk58bf70Vec *)(o + 0xec)) = g_unk009695f8;
  F(0x2dc) = 1.0f;
  F(0x2e0) = 1.0f;
  F(0x2e4) = 1.0f;
  if (flag == 0) {
    F(0x94) = 1.0f;
    I(0x84) = 0;
    F(0xa8) = 1.0f;
    *(u16 *)(o + 0xac) = 0;
    F(0x2d8) = 1.0f;
  }
#undef F
#undef I
}

// from saga-pc gameapi/rtl.cpp
// STUB: LEGOBATMAN 0x0058c2d0
f32 ApplyAntilights(RTL_LIGHT *light, RTL_DATA *lighting_data, f32 strength) {
  i32 index;
  f32 anti_strength = 0.0f;
  for (index = 0; index < lighting_data->anti_light_count; ++index) {
    if (lighting_data->anti_lights[index]->association_mask == 0 ||
        ((u16)(lighting_data->anti_lights[index]->association_mask) &
         (u16)(light->association_mask)) != 0) {
      anti_strength = anti_strength > lighting_data->anti_strengths[index]
                          ? anti_strength
                          : lighting_data->anti_strengths[index];
    }
  }
  strength *= 1.0f - anti_strength;
  return strength;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058c410
void rtlSetModifiers(f32 *values, char **names, i32 count) {
  modifiers = values;
  modifier_names = names;
  modifier_cnt = count > 32 ? 32 : count;
}

struct RtlDirectionEntry { // size 0x8c
  u8 pad00[0x5c];
  u8 active; // 0x5c
  u8 pad5d[0x0f];
  u16 user_id; // 0x6c
  u8 pad6e[0x1e];
};

// FUNCTION: LEGOBATMAN 0x0058b0b0
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id) {
  if (entries != NULL) {
    for (i32 i = 0; i < 0x80; i++) {
      if (entries[i].active != 0 && entries[i].user_id == user_id) {
        return i;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0058b0f0
extern "C" i32 rtlGetDirection(RtlDirectionEntry *entries, u32 index,
                               void **out) {
  if (entries != NULL && out != NULL && index <= 0x80) {
    *out = (u8 *)&entries[index] + 0x10;
    return 1;
  }
  return 0;
}

extern i32 rtltimer1;
extern f32 rtltimer1adv;
void NuTimeBarSlotReset(i32 a, i32 b);

__inline void NuVecClear(NUVEC *v);

struct NUVEC4;
extern i32 NuRndrSetSpecularLightPS(const NUVEC *direction,
                                    const NUVEC4 *intensity);
extern i32 dat_029f1bdc;
extern i32 dat_029f1be0;
extern i32 dat_029f1be4;
extern i32 dat_029f1be8;
extern i32 dat_029f1bfc;

void FUN_00588e50(char *a, char *b, char *c, char *d, char *e, char *f);

extern "C" i32 dat_029f1b40;
extern "C" i32 dat_029f1b44;
extern "C" i32 dat_029f1b48;
i32 NuRndrSetAmbientLightPS(const void *colour);
void FUN_00588d90(char *a, char *b, char *c, char *d, char *e, char *f);

// STUB: LEGOBATMAN 0x0058c440
void FUN_0058c440(char *obj) {
  FUN_00588d90(obj + 0xd4, obj + 0xbc, obj + 0xc8, obj + 0xec, obj + 0xe0,
               obj + 0xb0);
  dat_029f1b40 = *(i32 *)(obj + 0xf8);
  dat_029f1b44 = *(i32 *)(obj + 0xfc);
  dat_029f1b48 = *(i32 *)(obj + 0x100);
  NuRndrSetAmbientLightPS(obj + 0xf8);
}

// STUB: LEGOBATMAN 0x0058c4b0
void FUN_0058c4b0(char *obj) {
  FUN_00588e50(obj + 0xd4, obj + 0xbc, obj + 0xc8, obj + 0xec, obj + 0xe0,
               obj + 0xb0);
}

// STUB: LEGOBATMAN 0x0058c4f0
void FUN_0058c4f0(char *obj) {
  if (*(f32 *)(obj + 0x2e8) > 0.0f) {
    i32 *dir = (i32 *)(obj + 0x2dc);
    const NUVEC4 *z = 0;
    if ((const NUVEC4 *)dir != z) {
      dat_029f1bdc = dir[0];
      dat_029f1be0 = dir[1];
      dat_029f1be4 = dir[2];
      dat_029f1be8 = 0;
      dat_029f1bfc = 0;
      NuRndrSetSpecularLightPS((const NUVEC *)dir, z);
    } else {
      dat_029f1be8 = 1;
      dat_029f1bfc = 0;
      NuRndrSetSpecularLightPS((const NUVEC *)dir, z);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0058cba0
f32 Unk_0058cba0(char *p) {
  if (p != 0)
    return *(f32 *)(p + 0x2e8);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0058cbc0
void Unk_0058cbc0(char *p, f32 v) {
  if (p != 0)
    *(f32 *)(p + 0x2e8) = v;
}

// FUNCTION: LEGOBATMAN 0x0058cbf0
void Unk_0058cbf0(void) {}

struct RtlSrchView {
  u32 pad0[0x68 / 4];
  u16 pad0b;
  u16 f6a;
  u32 pad1[(0x84 - 0x6c) / 4];
  void *f84;
  u32 pad2[(0x94 - 0x88) / 4];
  f32 f94;
  u32 pad3[(0xac - 0x98) / 4];
  u16 fac;
  u16 pad4b;
  u32 pad4[(0x2ec - 0xb0) / 4];
};
extern char DAT_0086841c[];
void FUN_0058bf70(void *a, i32 b);
void FUN_0058cc00(void *a, void *b, void *c, i32 d, i32 e, void *f, i32 g,
                  i32 h);
void FUN_0058c560(void *a, i32 b, f32 c);
void FUN_0058dad0(void);
void NuTimeBarSlotBegin(i32 bar, i32 slot, const char *value);
void NuTimeBarSlotEnd(i32 bar, i32 slot);

// STUB: LEGOBATMAN 0x0058dce0
void FUN_0058dce0(void *a, RtlSrchView *p, void *c, i32 d, void *e, f32 f,
                  i32 g) {
  RtlSrchView buf;
  NuTimeBarSlotBegin(0, 6, DAT_0086841c);
  if (p == 0) {
    p = &buf;
    FUN_0058bf70(p, 1);
  } else {
    FUN_0058bf70(p, 0);
    if (p->f84 != 0 && ((RtlSrchView *)p->f84)->f6a != p->fac) {
      p->f84 = 0;
      p->f94 = 0.0f;
      p->fac = 0;
    }
  }
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    FUN_0058cc00(0, p, c, 0, 0, e, 0, g);
  }
  if (a != 0) {
    FUN_0058cc00(a, p, c, 0, 0, e, 0, g);
  }
  FUN_0058c560(c, d, f);
  FUN_0058dad0();
  NuTimeBarSlotEnd(0, 6);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// STUB: LEGOBATMAN 0x0058e140
void RtlApplyModifiersToChainPrivate(RTL_LIGHT *light) {
  const NUVEC zero = {0.0f, 0.0f, 0.0f};
  RTL_LIGHT *source;
  if (light->chain_lights != NULL && light->next_index != -1) {
    light->colour = zero;
    light->secondary_colour = zero;
    NuVecClear(&light->direction);
    source = &light->chain_lights[light->next_index];
    for (;;) {
      f32 scale = modifiers[source->modifier];
      light->colour.x += source->colour.x * scale;
      light->colour.y += source->colour.y * scale;
      light->colour.z += source->colour.z * scale;
      light->secondary_colour.x += source->secondary_colour.x * scale;
      light->secondary_colour.y += source->secondary_colour.y * scale;
      light->secondary_colour.z += source->secondary_colour.z * scale;
      light->direction.x += source->direction.x * scale;
      light->direction.y += source->direction.y * scale;
      light->direction.z += source->direction.z * scale;
      if (source->next_index == -1) {
        break;
      }
      source = &light->chain_lights[source->next_index];
    }
    NuVecNorm(&light->direction, &light->direction);
  }
}

extern f32 g_unk00a37484;
extern i32 rtl_light_mask;
void FUN_0058e330(f32 v);
struct RtlUpdItem {
  char pad0[0x58];
  u8 f58;
  char pad1[0x7a - 0x59];
  u8 f7a;
  char pad2[0x81 - 0x7b];
  char f81;
  char pad3[0x8c - 0x82];
};
struct RtlUpdView {
  char pad0[4];
  RtlUpdItem items[0x80];
};

// STUB: LEGOBATMAN 0x0058e6f0
void FUN_0058e6f0(RtlUpdView *view, f32 v) {
  g_unk00a37484 = v;
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    NULNKHDR *n = NuLstGetNext(rtl_dynamic_pool, NULL);
    while (n != NULL) {
      FUN_0058e330(v);
      n = NuLstGetNext(rtl_dynamic_pool, n);
    }
  }
  if (view != NULL) {
    RtlUpdItem *it = view->items;
    i32 i = 0;
    do {
      if (it->f58 == 0)
        break;
      if (it->f7a == 0xff) {
        char m = it->f81;
        if (m == 0 || rtl_light_mask == 0 || (rtl_light_mask & m) != 0) {
          FUN_0058e330(v);
        }
      }
      i++;
      it++;
    } while (i < 0x80);
  }
}

// FUNCTION: LEGOBATMAN 0x0058e7b0
void rtlFrameUpdate(f32 frame_time) {
  *(u16 *)&rtltimer1 += (u16)(i32)(rtltimer1adv * frame_time);
  NuTimeBarSlotReset(0, 6);
}

extern BURN_SET *edrtl_edit_burnset;
extern "C++" f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// GLOBAL: LEGOBATMAN 0x00a37488
extern i32 rtl_light_mask;
struct RtlLightView {
  char pad0[0x14];
  i32 type;
  char pad1[4];
  f32 radius;
  f32 x, y, z;
  char pad2[0x39 - 0x2c];
  char mask;
  char pad3[0x4c - 0x3a];
};

// STUB: LEGOBATMAN 0x0058e800
RtlLightView *rtlFindNearestLight(char *base, NUVEC *pos) {
  i32 best = -1;
  if (base == NULL)
    return NULL;
  i32 mask = rtl_light_mask;
  RtlLightView *lights = (RtlLightView *)(base + 0x4604);
  RtlLightView *l = lights;
  for (i32 i = 0; i < 32; i++, l++) {
    if (l->mask != 0 && mask != 0 && (mask & l->mask) == 0)
      continue;
    if (l->type == 0 || l->type >= 2)
      continue;
    f32 dy = pos->y - l->y;
    f32 dx = pos->x - l->x;
    f32 dz = pos->z - l->z;
    f32 d = dx * dx + dy * dy + dz * dz;
    if (!(d < l->radius * l->radius))
      continue;
    if (best == -1 || l->radius > lights[best].radius)
      best = i;
  }
  if (best == -1)
    return NULL;
  return &lights[best];
}

// FUNCTION: LEGOBATMAN 0x0058e8d0
// from saga-pc gameapi/rtl.cpp
void edrtlCalculateBurnout(BURN_SET *set, f32 *threshold, f32 *intensity,
                           f32 *dispersion, NUVEC *camera_position,
                           f32 frame_time) {
  i32 i;
  f32 nearest_distance = -1.0f;
  i32 nearest_index = -1;
  f32 desired_threshold;
  f32 desired_intensity;
  f32 desired_dispersion;
  if (set == NULL) {
    set = edrtl_edit_burnset;
  }
  if (set == NULL) {
    *threshold = 0.0f;
    *intensity = 0.0f;
    *dispersion = 0.0f;
    return;
  }

  for (i = 0; i < 32; ++i) {
    if (set->burnouts[i].active) {
      f32 distance =
          NuVecDist(camera_position, &set->burnouts[i].position, NULL);
      if (distance < set->burnouts[i].radius + set->burnouts[i].falloff &&
          (nearest_distance < 0.0f || distance < nearest_distance)) {
        nearest_index = i;
        nearest_distance = distance;
      }
    }
  }

  if (nearest_index != -1) {
    if (nearest_distance > set->burnouts[nearest_index].radius) {
      f32 fraction = (nearest_distance - set->burnouts[nearest_index].radius) /
                     set->burnouts[nearest_index].falloff;
      desired_threshold =
          (set->burnouts[nearest_index].threshold * (1.0f - fraction)) +
          (set->parameters.threshold * fraction);
      desired_intensity =
          set->burnouts[nearest_index].intensity * (1.0f - fraction) +
          set->parameters.intensity * fraction;
      desired_dispersion =
          set->burnouts[nearest_index].flare * (1.0f - fraction) +
          set->parameters.dispersion * fraction;
    } else {
      desired_threshold = set->burnouts[nearest_index].threshold;
      desired_intensity = set->burnouts[nearest_index].intensity;
      desired_dispersion = set->burnouts[nearest_index].flare;
    }
  } else {
    desired_threshold = set->parameters.threshold;
    desired_intensity = set->parameters.intensity;
    desired_dispersion = set->parameters.dispersion;
  }

  if (set->snap_next) {
    set->parameters_copy.threshold = desired_threshold;
    *threshold = set->parameters_copy.threshold;
    set->parameters_copy.intensity = desired_intensity;
    *intensity = set->parameters_copy.intensity;
    set->parameters_copy.dispersion = desired_dispersion;
    *dispersion = set->parameters_copy.dispersion;
    set->snap_next = 0;
    return;
  } else {
    f32 step = set->normal_rate * frame_time;
    if (desired_threshold > set->parameters_copy.threshold) {
      set->parameters_copy.threshold =
          (set->parameters_copy.threshold + step) > desired_threshold
              ? desired_threshold
              : (set->parameters_copy.threshold + step);
    } else if (desired_threshold < set->parameters_copy.threshold) {
      set->parameters_copy.threshold =
          desired_threshold > (set->parameters_copy.threshold - step)
              ? desired_threshold
              : (set->parameters_copy.threshold - step);
    }
    if (desired_dispersion > set->parameters_copy.dispersion) {
      set->parameters_copy.dispersion =
          desired_dispersion > (set->parameters_copy.dispersion + step)
              ? desired_dispersion
              : (set->parameters_copy.dispersion + step);
    } else if (desired_dispersion < set->parameters_copy.dispersion) {
      set->parameters_copy.dispersion =
          (set->parameters_copy.dispersion - step) > desired_dispersion
              ? desired_dispersion
              : (set->parameters_copy.dispersion - step);
    }

    if (!set->settling && !set->overshooting_up && !set->overshooting_down) {
      if (desired_intensity >=
          set->overshoot_cutin + set->parameters_copy.intensity) {
        set->overshooting_up = 1;
      } else if (set->parameters_copy.intensity - set->overshoot_cutin >=
                 desired_intensity) {
        set->overshooting_down = 1;
      }
    }

    if (set->overshooting_up || set->overshooting_down) {
      f32 intensity_target;
      step = set->overshoot_rate * frame_time;
      if (set->overshooting_up) {
        intensity_target = desired_intensity + set->overshoot_amount;
        if (intensity_target > set->overbright_cap) {
          intensity_target = desired_intensity > set->overbright_cap
                                 ? desired_intensity
                                 : set->overbright_cap;
        }
      } else {
        intensity_target = desired_intensity - set->overshoot_amount;
        if (intensity_target < set->overdark_cap) {
          intensity_target = set->overdark_cap > desired_intensity
                                 ? desired_intensity
                                 : set->overdark_cap;
        }
      }
      desired_intensity = intensity_target;
    }
    if (desired_intensity > set->parameters_copy.intensity) {
      set->parameters_copy.intensity =
          (set->parameters_copy.intensity + step) > desired_intensity
              ? desired_intensity
              : (set->parameters_copy.intensity + step);
    } else if (desired_intensity < set->parameters_copy.intensity) {
      set->parameters_copy.intensity =
          desired_intensity > (set->parameters_copy.intensity - step)
              ? desired_intensity
              : (set->parameters_copy.intensity - step);
    }
    if (set->settling && desired_intensity == set->parameters_copy.intensity) {
      set->settling = 0;
    }
    if ((set->overshooting_up || set->overshooting_down) &&
        desired_intensity == set->parameters_copy.intensity) {
      set->overshooting_up = 0;
      set->overshooting_down = 0;
      set->settling = 1;
    }
  }
  *threshold = set->parameters_copy.threshold;
  *intensity = set->parameters_copy.intensity;
  *dispersion = set->parameters_copy.dispersion;
}

// FUNCTION: LEGOBATMAN 0x0058ed40
#include <string.h>
// from saga-pc gameapi/rtl.cpp
void edrtlCalculateBurnoutEx(BURN_SET *set, BURN_PARAMETERS *parameters,
                             NUVEC *camera_position, f32 frame_time) {
  memcpy(parameters, &set->parameters, sizeof(*parameters));
  edrtlCalculateBurnout(set, &parameters->threshold, &parameters->intensity,
                        &parameters->dispersion, camera_position, frame_time);
}

struct Unk0058f070 {
  virtual ~Unk0058f070();
};

i32 edrtlBurnoutLoadSet(char *, BURN_SET *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058f000
BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer, i32 unused_end) {
  BURN_SET *set;
  buffer->addr = (buffer->addr + 3) & ~3u;
  set = (BURN_SET *)buffer->addr;
  edrtlInitBurnset(set);
  set->loaded = edrtlBurnoutLoadSet(filename, set);
  edrtl_edit_burnset = set;
  buffer->addr += sizeof(BURN_SET);
  return set;
}

// STUB: LEGOBATMAN 0x0058f070
Unk0058f070::~Unk0058f070() {}

void NuMtxAlignZ(f32 *m, V3I *v);
// FUNCTION: LEGOBATMAN 0x0058f0b0

void EdRefRTL::GetMemberData(void *object, i32 requested_type, void *data,
                             i32) {
  RTL_LIGHT_VIEW *light = static_cast<RTL_LIGHT_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000002:
    sprintf(static_cast<char *>(data), "Light%d", ((i32)light >> 6) & 0xfff);
    break;
  case 0x80000003: {
    f32 *matrix = static_cast<f32 *>(data);
    NuMtxCopyInline(matrix, (f32 *)&vumtx_identity);
    *reinterpret_cast<V3I *>(matrix + 12) = light->position;
    NuMtxAlignZ(matrix, &light->direction);
    break;
  }
  case 0x80000004:
    *static_cast<i32 *>(data) = light->type;
    break;
  case 0x80000005:
    *static_cast<i32 *>(data) = light->flag_disabled;
    break;
  case 0x80000006:
    *static_cast<i32 *>(data) = light->flag_shadow;
    break;
  case 0x80000007:
    *static_cast<i32 *>(data) = light->flag_specular;
    break;
  case 0x80000008:
    *static_cast<i32 *>(data) = light->flag_extra;
    break;
  case 0x80000009:
    *static_cast<f32 *>(data) = light->inner_radius;
    break;
  case 0x8000000a:
    *static_cast<f32 *>(data) = light->outer_radius;
    break;
  case 0x8000000b:
    *static_cast<i32 *>(data) = static_cast<u16>(light->association_mask);
    break;
  case 0x8000000c:
    *static_cast<i32 *>(data) = static_cast<u16>(light->exclusion_mask);
    break;
  case 0x8000000d:
    *static_cast<i32 *>(data) = light->user_id;
    break;
  case 0x8000000e:
    *static_cast<i32 *>(data) = light->group_id;
    break;
  case 0x8000000f:
    *static_cast<i32 *>(data) = light->modifier;
    break;
  }
}

extern f32 g_unk0095e224;
extern "C" void FUN_006878f0(f32 *m, f32 *rot);

struct V3 {
  f32 x, y, z;
};
// STUB: LEGOBATMAN 0x0058f250
void __stdcall FUN_0058f250(f32 *m, f32 *p) {
  V3 pos = *(V3 *)p;
  V3 rot = *(V3 *)(p + 3);
  V3 off;
  V3 t;
  f32 nk = -g_unk0095e224;
  rot.x = rot.x * nk;
  rot.y = nk * rot.y;
  rot.z = nk * rot.z;
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  FUN_006878f0(m, (f32 *)&rot);
  off.x = rot.x * -0.5;
  off.y = rot.y * -0.5;
  off.z = -0.5 * rot.z;
  t.x = pos.x + off.x;
  t.y = pos.y + off.y;
  t.z = pos.z + off.z;
  m[12] = t.x;
  m[13] = t.y;
  m[14] = t.z;
  m[15] = 1.0f;
}
