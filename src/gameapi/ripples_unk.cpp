// gameapi/ripples_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

struct RIPPLEEFFECT_s {
  u8 start_color[4];       // 0x00
  u8 end_color[4];         // 0x04
  f32 lifetime;            // 0x08
  f32 initial_size;        // 0x0c
  f32 end_size;            // 0x10
  char texture_name[0x10]; // 0x14
  void *material;          // 0x24
};

typedef struct nufpar_s {
  u32 pad0[0x910 / 4];
  char *word_buf; // 0x910
} NUFPAR;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
void NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
void InitRippleMtl(char *name, void **material, VARIPTR *buf, VARIPTR *end);

// GLOBAL: LEGOBATMAN 0x00967130
extern u8 RippleEffect_ConfigKeywords[];
// GLOBAL: LEGOBATMAN 0x00ad1bec
extern WORLDINFO_s *RE_worldinfo;
// GLOBAL: LEGOBATMAN 0x00ad1bf0
extern RIPPLEEFFECT_s *RE_rippleeffect;

i32 NuFParGetInt(NUFPAR *parser);
int NuStrLen(const char *s);
int NuStrCpy(char *dst, const char *src);

// FUNCTION: LEGOBATMAN 0x00655b50
void RE_texture_name(NUFPAR *parser) {
  if (NuFParGetWord(parser) && NuStrLen(parser->word_buf) < 16)
    NuStrCpy(RE_rippleeffect->texture_name, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00655ba0
void RE_start_colour(NUFPAR *parser) {
  RE_rippleeffect->start_color[0] = NuFParGetInt(parser);
  RE_rippleeffect->start_color[1] = NuFParGetInt(parser);
  RE_rippleeffect->start_color[2] = NuFParGetInt(parser);
  RE_rippleeffect->start_color[3] = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00655bf0
void RE_end_colour(NUFPAR *parser) {
  RE_rippleeffect->end_color[0] = NuFParGetInt(parser);
  RE_rippleeffect->end_color[1] = NuFParGetInt(parser);
  RE_rippleeffect->end_color[2] = NuFParGetInt(parser);
  RE_rippleeffect->end_color[3] = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00655ca0
void RippleEffects_Configure(WORLDINFO_s *world, char *config) {
  world->ripple_effects = 0;
  world->ripple_effect_count = 0;
  NUFPAR *parser = NuFParCreateMem("rippleeffects", config, 0xffff);
  if (parser == 0)
    return;
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->ripple_effects = (RIPPLEEFFECT_s *)world->buf104.addr;
  RIPPLEEFFECT_s *effect = world->ripple_effects;
  NuFParPushCom(parser, RippleEffect_ConfigKeywords);
  i32 active = 0;
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == 0)
      continue;
    if (active) {
      if (NuStrICmp(parser->word_buf, "rippleeffects_end") == 0) {
        active = 0;
        if (effect->texture_name[0] != 0) {
          effect++;
          world->ripple_effect_count++;
        }
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (world->ripple_effect_count < 2 &&
               NuStrICmp(parser->word_buf, "rippleeffects_start") == 0) {
      active = 1;
      effect->lifetime = 2.0f;
      RE_worldinfo = world;
      RE_rippleeffect = effect;
      effect->initial_size = 0.0f;
      effect->texture_name[0] = 0;
      effect->end_size = 1.0f;
      effect->start_color[0] = 0x40;
      effect->start_color[1] = 0x40;
      effect->start_color[2] = 0x40;
      effect->start_color[3] = 0xff;
      effect->end_color[0] = 0;
      effect->end_color[1] = 0;
      effect->end_color[2] = 0;
      effect->end_color[3] = 0;
      effect->material = 0;
    }
  }
  NuFParDestroy(parser);
  if (world->ripple_effect_count > 0) {
    world->buf104.addr =
        ((u32)(world->ripple_effects + world->ripple_effect_count) + 15) & ~15;
    for (i32 i = 0; i < world->ripple_effect_count; i++)
      InitRippleMtl(world->ripple_effects[i].texture_name,
                    &world->ripple_effects[i].material, &world->buf104,
                    &world->bufEnd108);
  } else {
    world->ripple_effects = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00967124
extern char *RippleEffectNames[2];

// FUNCTION: LEGOBATMAN 0x00655e50
i32 LookupRippleEffectIndex(char *name) {
  for (i32 i = 0; i < 2; i++) {
    if (NuStrICmp(RippleEffectNames[i], name) == 0)
      return i;
  }
  return -1;
}

struct RIPPLE_NODE {
  u8 pad0[0x30];
  f32 m30, m31, m32; // 0x30
  u8 pad3c[4];
  f32 vx, vy, vz; // 0x40
  u8 pad4c[4];
  f32 initial_size; // 0x50
  f32 size;         // 0x54
  f32 growth;       // 0x58
  u8 start_rgba[4]; // 0x5c
  u8 rgba[4];       // 0x60
  u8 end_rgba[4];   // 0x64
  f32 age;          // 0x68
  f32 lifetime;     // 0x6c
  f32 delay;        // 0x70
  u16 flags;        // 0x74
  u8 pad76[2];
  RIPPLE_NODE *next;     // 0x78
  RIPPLE_NODE *previous; // 0x7c
};

struct RIPPLE_SET {
  u16 capacity;           // 0x00
  u16 active_count;       // 0x02
  RIPPLE_NODE *nodes;     // 0x04
  RIPPLE_NODE *free_head; // 0x08
  RIPPLE_NODE *newest;    // 0x0c
  RIPPLE_NODE *oldest;    // 0x10
};

extern RIPPLE_NODE **eraselist;

static void SetupMainPoolPtrs(RIPPLE_NODE *nodes, i32 count) {
  i32 i;
  if (nodes != NULL) {
    for (i = 1; i < count - 1; ++i) {
      nodes[i].next = &nodes[i + 1];
      nodes[i].previous = &nodes[i - 1];
    }
    nodes[0].next = &nodes[1];
    nodes[0].previous = &nodes[count - 1];
    nodes[count - 1].next = &nodes[0];
    nodes[count - 1].previous = &nodes[count - 2];
  }
}

static RIPPLE_SET *RippleAllocSet(VARIPTR *buffer) {
  RIPPLE_SET *set = (RIPPLE_SET *)((buffer->addr + 3) & ~3u);
  buffer->addr = (u32)(set + 1);
  return set;
}

static RIPPLE_NODE *RippleAllocNodes(VARIPTR *buffer, i32 count) {
  RIPPLE_NODE *nodes = (RIPPLE_NODE *)((buffer->addr + 127) & ~127u);
  buffer->addr = (u32)nodes + count * sizeof(*nodes);
  return nodes;
}

static RIPPLE_NODE **RippleAllocEraseList(VARIPTR *buffer, i32 count) {
  RIPPLE_NODE **erase_list = (RIPPLE_NODE **)((buffer->addr + 3) & ~3u);
  buffer->addr = (u32)(erase_list + count);
  return erase_list;
}

static RIPPLE_NODE *RippleAllocPool(VARIPTR *buffer, i32 count) {
  RIPPLE_NODE *nodes = RippleAllocNodes(buffer, count);
  SetupMainPoolPtrs(nodes, count);
  eraselist = RippleAllocEraseList(buffer, count);
  return nodes;
}

extern "C" void *memset(void *, int, unsigned int);

struct RippleResetView {
  u16 count;
  u16 pad2;
  RIPPLE_NODE *nodes;
  RIPPLE_NODE *head;
  u32 f0c;
  u32 f10;
};

// STUB: LEGOBATMAN 0x00655ef0
void RippleReset(RippleResetView *v) {
  u32 size = v->count << 7;
  RIPPLE_NODE *nodes = v->nodes;
  u16 count = v->count;
  memset(nodes, 0, size);
  *(u32 *)v = 0;
  v->head = 0;
  v->f0c = 0;
  v->f10 = 0;
  v->nodes = nodes;
  v->count = count;
  SetupMainPoolPtrs(nodes, count);
  v->head = v->nodes;
}

// from saga-pc legoapi/ripples.cpp
// FUNCTION: LEGOBATMAN 0x00655fa0
void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end,
                 i32 count) {
  RIPPLE_NODE *nodes;
  i32 node_count;
  *result = RippleAllocSet(buffer);
  node_count = count <= 0 ? 0 : count;
  if (node_count >= 64) {
    node_count = 64;
  }
  (*result)->capacity = (u16)node_count;
  (*result)->active_count = 0;
  nodes = RippleAllocPool(buffer, (*result)->capacity);
  (*result)->nodes = nodes;
  (*result)->free_head = (*result)->nodes;
  (*result)->newest = NULL;
  (*result)->oldest = NULL;
}

// STUB: LEGOBATMAN 0x00656040
RIPPLE_NODE *RippleAllocNode(RIPPLE_SET *set) {
  if (set->active_count < set->capacity) {
    RIPPLE_NODE *node = set->free_head;
    RIPPLE_NODE *newest = set->newest;
    RIPPLE_NODE *free_head;
    if (node->next == node) {
      free_head = NULL;
    } else {
      node->next->previous = node->previous;
      node->previous->next = node->next;
      free_head = node->next;
    }
    if (newest != NULL) {
      node->next = newest->next;
      newest->next->previous = node;
      node->previous = newest;
      newest->next = node;
    } else {
      node->next = node;
      node->previous = node;
    }
    set->active_count++;
    set->free_head = free_head;
    set->newest = node;
    if (set->active_count == set->capacity) {
      set->free_head = NULL;
    }
    return node;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006560b0
static void RippleFreeNode(RIPPLE_SET *set, RIPPLE_NODE *node) {
  RIPPLE_NODE *free_head = set->free_head;
  RIPPLE_NODE *newest = set->newest;
  if (set->active_count > 0) {
    if (node->previous != NULL) {
      node->previous->next = node->next;
    } else {
      newest = node->next;
    }
    if (node->next != NULL) {
      node->next->previous = node->previous;
    }
    if (free_head == NULL) {
      node->previous = node;
      node->next = node;
    } else {
      node->next = free_head->next;
      free_head->next = node;
      node->previous = free_head;
      node->next->previous = node;
    }
    --set->active_count;
    set->free_head = node;
    set->newest = newest;
    if (set->active_count == 0) {
      set->newest = NULL;
      set->oldest = NULL;
    }
  }
}

extern f32 FRAMETIME;
extern RIPPLE_NODE **eraselist;
extern i32 RippleEraseCount;

// STUB: LEGOBATMAN 0x00656220
void UpdateRippleSet(RIPPLE_SET *set) {
  RIPPLE_NODE *node;
  RIPPLE_NODE *next;
  i32 i;
  if (set == NULL) {
    return;
  }
  node = set->newest;
  i32 count = RippleEraseCount;
  RIPPLE_NODE **list = eraselist;
  for (i = 0; i < set->active_count; ++i) {
    if (node == NULL) {
      continue;
    }
    next = node->next;
    if (node->age <= node->lifetime) {
      if (node->delay > 0.0f) {
        node->delay -= FRAMETIME;
      } else {
        f32 ratio = node->age / node->lifetime;
        u16 flags = node->flags;
        if ((flags & 1) != 0) {
          node->initial_size = node->size + (node->growth - node->size) * ratio;
        }
        if ((flags & 2) != 0) {
          node->start_rgba[3] =
              (u8)(i32)(node->rgba[3] +
                        (node->end_rgba[3] - node->rgba[3]) * ratio);
        }
        if ((flags & 4) != 0) {
          node->start_rgba[0] =
              (u8)(i32)(node->rgba[0] +
                        (node->end_rgba[0] - node->rgba[0]) * ratio);
          node->start_rgba[1] =
              (u8)(i32)(node->rgba[1] +
                        (node->end_rgba[1] - node->rgba[1]) * ratio);
          node->start_rgba[2] =
              (u8)(i32)(node->rgba[2] +
                        (node->end_rgba[2] - node->rgba[2]) * ratio);
        }
        if ((flags & 8) != 0) {
          node->m30 += node->vx;
          node->m31 += node->vy;
          node->m32 += node->vz;
        }
      }
      node->age += FRAMETIME;
    } else {
      list[count++] = node;
    }
    node = next;
  }
  for (i = 0; i < count; ++i) {
    node = list[i];
    if (node != NULL) {
      if (node == set->oldest) {
        set->oldest = node->next;
      }
      RippleFreeNode(set, node);
    }
    list[i] = NULL;
  }
  RippleEraseCount = 0;
}

void NuMtlDestroy(void *material);
void FUN_00728460(int);

struct RippleMtlEntry {
  char pad0[0x24];
  char *mtl;
};
struct RippleMtlOwner {
  char pad0[0x4808];
  RippleMtlEntry *entries;
  int count;
};

extern u32 PickupFlickerFrame;
extern "C" void DrawRipple(RIPPLE_NODE *node);

// FUNCTION: LEGOBATMAN 0x006565d0
void DrawRippleSet(RIPPLE_SET *set) {
  if (PickupFlickerFrame >= 3) {
    if (set != NULL) {
      RIPPLE_NODE *node = set->newest;
      for (i32 i = 0; i < set->active_count; i++) {
        if (node != NULL) {
          DrawRipple(node);
          node = node->next;
        }
      }
    }
  }
}

struct NURND_VERTEX3D {
  NUVEC position;
  NUVEC normal;
  u32 colour;
  f32 u, v;
};
void NuRndrTriStrip3dClip(NURND_VERTEX3D *vertices, i32 count, NUMTX *matrix,
                          void *material);

// FUNCTION: LEGOBATMAN 0x00656470
extern "C" void DrawRipple(RIPPLE_NODE *node) {
  NURND_VERTEX3D vertices[4];
  NUMTX matrix;
  NUVEC extent;
  NUVEC corners[4];
  extent.y = node->initial_size;
  corners[0].x = 0;
  corners[0].y = extent.y;
  corners[0].z = 0;
  extent.x = -extent.y;
  corners[1].x = extent.x;
  corners[1].y = 0;
  corners[1].z = 0;
  corners[2].x = -corners[0].x;
  corners[2].y = extent.x;
  corners[2].z = 0;
  corners[3].x = -extent.x;
  corners[3].y = -corners[1].y;
  corners[3].z = 0;
  vertices[0].position = corners[0];
  vertices[1].position = corners[1];
  vertices[2].position = corners[3];
  vertices[3].position = corners[2];
  vertices[0].u = 1;
  vertices[0].v = 0;
  vertices[1].u = 0;
  vertices[1].v = 0;
  vertices[2].u = 1;
  vertices[2].v = 1;
  vertices[3].u = 1;
  vertices[3].v = 0;
  u32 colour = *(u32 *)(node->start_rgba);
  vertices[0].colour = colour;
  vertices[1].colour = colour;
  vertices[2].colour = colour;
  vertices[3].colour = colour;
  matrix = *(NUMTX *)node;
  NuRndrTriStrip3dClip(vertices, 4, &matrix, *(void **)((char *)node + 0x4c));
}

// FUNCTION: LEGOBATMAN 0x00656610
void FUN_00656610(RippleMtlOwner *owner) {
  int i;
  for (i = 0; i < owner->count; i++) {
    char *m = owner->entries[i].mtl;
    if (m != NULL) {
      FUN_00728460(*(short *)(m + 0x74));
      NuMtlDestroy(owner->entries[i].mtl);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00656660
void RE_effect_type(NUFPAR *parser) {
  if (NuFParGetWord(parser)) {
    i32 index = LookupRippleEffectIndex(parser->word_buf);
    if (index != -1)
      RE_worldinfo->ripple_effect_indices[index] =
          RE_worldinfo->ripple_effect_count;
  }
}

#if 0
#include "../nu2api/numath/numtx.h"

#include "../nu2api/numath/nuvec.h"

struct ripple_set_s {
    union {
        u32 reset_state;
        struct {
            u16 count;
            union {
                u16 free_count;
                u16 active_count;
            };
        };
    };
    ripple_node_s *nodes;
    union {
        ripple_node_s *current;
        ripple_node_s *free_head;
    };
    union {
        void *field_0x0c;
        ripple_node_s *newest;
    };
    union {
        void *field_0x10;
        ripple_node_s *oldest;
    };
};

struct RGBA {
    union {
        u32 value;
        struct {
            u8 r, g, b, a;
        };
    };
};

struct ripple_node_s {
    union {
        u8 pad_0x00[0x78];
        struct {
            NUMTX matrix;
            NUVEC velocity;
            struct numtl_s *material;
            f32 size;
            f32 initial_size;
            f32 growth;
            RGBA color;
            RGBA start_color;
            RGBA end_color;
            f32 age;
            f32 lifetime;
            f32 delay;
            u16 flags;
            u16 reserved_76;
        };
    };
    ripple_node_s *next;
    ripple_node_s *previous;
};

// the attribs byte6 bit7 set (asm has no `orb $0x80,0x46` here). The material
// is queued for dynamic display-list creation and the platform pass runs with
// is_3d=1 (no has_no_transform bit). Byte6 clear keeps NuMtlUpdatePS on the
// RetrieveShaderVariant path instead of the vtx_desc bit2 poke path.
extern "C" NUMTL *NuMtlCreate3D(i32 count);

NUVEC v000;

// from saga legoapi/items/fx/ripples.cpp
// STUB: LEGOBATMAN 0x00656130
// callee FUN_00656040 (list-node alloc) takes the set in ecx: register-arg
// static
void AddRipple(ripple_set_s *set, numtx_s *matrix, float size, float growth, float lifetime, float delay,
               RGBA start_color, RGBA end_color, i32 flags, numtl_s *material, nuvec_s *velocity) {
    if (material == NULL)
        return;
    if (set == NULL)
        return;
    u16 active_count = set->active_count;
    u16 capacity = set->count;
    ripple_node_s *newest = set->newest;
    ripple_node_s *node = set->free_head;
    if (!(active_count < capacity)) {
        node = set->oldest;
        set->newest = node;
        set->oldest = node->next;
    } else {
        ripple_node_s *next_free;
        if (node != node->next) {
            node->next->previous = node->previous;
            node->previous->next = node->next;
            next_free = node->next;
        } else {
            next_free = NULL;
        }
        if (newest == NULL) {
            node->next = node;
            node->previous = node;
        } else {
            ripple_node_s *next = newest->next;
            node->next = next;
            newest->next = node;
            next->previous = node;
            node->previous = newest;
        }
        set->free_head = next_free;
        ++active_count;
        set->active_count = active_count;
        set->newest = node;
        if (active_count == capacity)
            set->free_head = NULL;
        if (set->oldest == NULL)
            set->oldest = node;
    }
    node->matrix = *matrix;
    node->material = material;
    node->initial_size = size;
    node->size = size;
    node->flags = static_cast<u16>(flags);
    node->lifetime = lifetime;
    node->start_color = start_color;
    node->growth = growth;
    node->end_color = end_color;
    node->color = start_color;
    node->age = 0.0f;
    node->delay = delay;
    if (velocity != NULL)
        node->velocity = *velocity;
    else
        node->velocity = v000;
}
#endif

f32 NuFParGetFloat(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x00655c40
void RE_life(NUFPAR *parser) {
  RE_rippleeffect->lifetime = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00655c60
void RE_start_radius(NUFPAR *parser) {
  RE_rippleeffect->initial_size = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00655c80
void RE_end_radius(NUFPAR *parser) {
  RE_rippleeffect->end_size = NuFParGetFloat(parser);
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00655b30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006566a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00656740
static f32 NuCosApprox(i32 angle);

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
extern "C" char *NuStrIStr(char *str, char *sub);
int NuAToI(const char *s);

// WORLDINFO +0x53b4
class LightningManager {
public:
  void Unk00656a10(i32 frame, nuhspecial_s *special);
  LightningManager();
  void Init();
  static void Lightning_Configure(WORLDINFO_s *world, char *buffer);

  u8 pad0[3];
  i8 strike_count; // 0x03
  u8 pad4[0xcc - 4];
  struct {
    i32 frame;
    u8 pad4[0x18 - 4];
  } strikes[32]; // 0xcc
};

#define LM_OF(w) (*(LightningManager **)((u8 *)(w) + 0x53b4))

// FUNCTION: LEGOBATMAN 0x00657160
void LMC_AddCutSceneStrike(NUFPAR *parser) {
  nuhspecial_s special;
  WORLDINFO_s *world = WorldInfo_CurrentlyLoading();
  i32 frame = -1;
  char *special_name = NULL;
  while (NuFParGetWord(parser)) {
    if (NuStrIStr(parser->word_buf, "frame") != NULL)
      frame = NuAToI(parser->word_buf + NuStrLen("frame "));
    else if (NuStrIStr(parser->word_buf, "special") != NULL)
      special_name = parser->word_buf + NuStrLen("special ");
  }
  if (frame != -1) {
    if (special_name != NULL) {
      NuSpecialFind(world->scn140, &special, special_name, 0);
      LM_OF(world)->Unk00656a10(frame, &special);
      return;
    }
    LightningManager *lm = LM_OF(world);
    if (lm->strike_count < 32) {
      lm->strikes[lm->strike_count].frame = frame;
      lm->strike_count++;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00967218
extern u8 Lightning_ConfigKeywords[];

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void NuMtlDestroy(void *material);

struct LightningMtlView {
  char pad0[0x3dc];
  void *mtl_a;
  void *mtl_b;
  void DestroyMtls();
};

// FUNCTION: LEGOBATMAN 0x00657260
LightningManager::LightningManager() { Init(); }

// FUNCTION: LEGOBATMAN 0x00657270
void LightningMtlView::DestroyMtls() {
  if (mtl_b != NULL) {
    NuMtlDestroy(mtl_b);
  }
  if (mtl_a != NULL) {
    NuMtlDestroy(mtl_a);
  }
}

// FUNCTION: LEGOBATMAN 0x006572a0
void LightningManager::Lightning_Configure(WORLDINFO_s *world, char *buffer) {
  if (LM_OF(world) == NULL) {
    NUFPAR *parser = NuFParCreateMem("lightning", buffer, 0xffff);
    if (parser != NULL) {
      NuFParPushCom(parser, Lightning_ConfigKeywords);
      while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "lightning_start") == 0) {
            LightningManager *lm = (LightningManager *)GameBufferAlloc(
                &world->buf104, &world->bufEnd108, 0x3e4);
            LM_OF(world) = lm != NULL ? (lm->Init(), lm) : NULL;
          } else if (NuStrICmp(parser->word_buf, "lightning_end") == 0) {
            break;
          } else if (LM_OF(world) != NULL) {
            NuFParInterpretWord(parser);
          }
        }
      }
      NuFParDestroy(parser);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_ripples_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
