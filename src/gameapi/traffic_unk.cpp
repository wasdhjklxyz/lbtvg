// gameapi/traffic_unk.cpp: traffic animation config parsers (saga
// legoapi/items/objects/traffic.cpp); file name unproven.

#include "../nu2api/nucore/common.h"
#ifndef NULL
#define NULL 0
#endif
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00658e40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

struct nugscn_s;
struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

struct TRAFFICANIM_s {
  nuhspecial_s special; // 0x00
  void *animation;      // 0x0c
  f32 lifetime;         // 0x10
  f32 tfactor;          // 0x14
  f32 frame_interval;   // 0x18
  f32 rand_interval;    // 0x1c
  u8 pad20[0x24 - 0x20];
  f32 y_offset;             // 0x24
  i8 vehicle_indices[0x10]; // 0x28
  u8 pad38[0x138 - 0x38];
  i8 vehicle_count; // 0x138
  u8 pad139[0x13c - 0x139];
  f32 spawn_timer; // 0x13c
};

struct TRAFFICANIMSYS_s {
  TRAFFICANIM_s animations[64]; // 0x0000
  nuhspecial_s vehicles[0x10];  // 0x5000
  u8 pad50c0[0x77e0 - 0x50c0];
  i8 animation_count; // 0x77e0
  i8 vehicle_count;   // 0x77e1
};

struct TRAFFICWORLD_s {
  u8 pad0[0x140];
  nugscn_s *current_gscn; // 0x140
};

// GLOBAL: LEGOBATMAN 0x00ad1c08
static TRAFFICANIMSYS_s *parse_trafficanimsys;
// GLOBAL: LEGOBATMAN 0x00ad1c0c
static TRAFFICANIM_s *parse_trafficanim;
// GLOBAL: LEGOBATMAN 0x00ad1c10
static TRAFFICANIM_s reference_trafficanim;
// GLOBAL: LEGOBATMAN 0x00ad1d50
extern TRAFFICWORLD_s *parse_worldinfo;

// FUNCTION: LEGOBATMAN 0x00658e60
void TrafficAnim_yoffset(NUFPAR *parser) {
  if (parse_trafficanim != 0)
    parse_trafficanim->y_offset = NuFParGetFloat(parser);
}

struct TRAFFICINSTANIM_s {
  u8 pad0[0x40];
  f32 tfactor; // 0x40
  u8 pad44[0x5c - 0x44];
  u16 anim_ix; // 0x5c
};

struct TRAFFICSCENE_s {
  u8 pad0[0x54];
  void **instance_animation_data; // 0x54
};

TRAFFICINSTANIM_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x009674d8
extern u8 TrafficAnim_ConfigKeywords[];

// FUNCTION: LEGOBATMAN 0x00658e80
// The parse globals are file statics (Mac: local bss); as externs the count
// byte was compared in memory and reloaded.
void Traffic_animobj(NUFPAR *parser) {
  if (NuFParGetWord(parser) == 0)
    return;
  nuhspecial_s special;
  if (NuSpecialFind(parse_worldinfo->current_gscn, &special, parser->word_buf,
                    1) == 0)
    return;
  TRAFFICINSTANIM_s *instance_animation = NuSpecialGetInstAnim(&special);
  if (!(instance_animation == 0 ||
        parse_trafficanimsys->animation_count >= 64)) {
    TRAFFICANIM_s *animation =
        &parse_trafficanimsys
             ->animations[parse_trafficanimsys->animation_count++];
    *animation = reference_trafficanim;
    animation->special = special;
    animation->tfactor = instance_animation->tfactor;
    animation->animation =
        ((TRAFFICSCENE_s *)animation->special.scene)
            ->instance_animation_data[instance_animation->anim_ix];
    parse_trafficanim = animation;
    NuFParPushCom(parser, TrafficAnim_ConfigKeywords);
    while (NuFParGetWord(parser) != 0)
      NuFParInterpretWord(parser);
    NuFParPopCom(parser);
  }
}

// FUNCTION: LEGOBATMAN 0x00658f90
void Traffic_frame_interval(NUFPAR *parser) {
  reference_trafficanim.frame_interval = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658fb0
void Traffic_rand_interval(NUFPAR *parser) {
  reference_trafficanim.rand_interval = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658fd0
void Traffic_tfactor(NUFPAR *parser) {
  reference_trafficanim.tfactor = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658ff0
i32 TrafficFindVehicleUnk00658ff0(char *name) {
  i32 i;
  if (name != 0 && parse_worldinfo != 0 && parse_trafficanimsys != 0) {
    for (i = 0; i < parse_trafficanimsys->vehicle_count; i++) {
      if (NuStrICmp(name,
                    NuSpecialGetName(&parse_trafficanimsys->vehicles[i])) == 0)
        return i;
    }
    if (parse_trafficanimsys->vehicle_count < 0x10) {
      if (NuSpecialFind(parse_worldinfo->current_gscn,
                        &parse_trafficanimsys
                             ->vehicles[parse_trafficanimsys->vehicle_count],
                        name, 1) != 0) {
        TRAFFICANIMSYS_s *sys = parse_trafficanimsys;
        sys->vehicle_count++;
        return sys->vehicle_count - 1;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006590c0
void Traffic_vehicle(NUFPAR *parser) {
  if (NuFParGetWord(parser) && parse_trafficanimsys != 0 &&
      reference_trafficanim.vehicle_count < 0x10) {
    i32 index = TrafficFindVehicleUnk00658ff0(parser->word_buf);
    if (index >= 0)
      reference_trafficanim
          .vehicle_indices[reference_trafficanim.vehicle_count++] = index;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_traffic_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct TWorldView {
  char pad0[0x104];
  VARIPTR giz_buffer; // 0x104
  VARIPTR buffer_end; // 0x108
  char pad10c[0x140 - 0x10c];
  nugscn_s *current_gscn; // 0x140
  char pad144[0x52f0 - 0x144];
  TRAFFICANIMSYS_s *trafficanim_sys; // 0x52f0
};
struct TMtx {
  f32 m[4][4];
};
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
void *GameBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void EvalAnim(nuhspecial_s *special, f32 frame, TMtx *m, i32 flag);
u16 NuPortalWhichRoom(nugscn_s *scene, f32 *pos);
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);
extern "C" void *memset(void *, int, unsigned int);

// STUB: LEGOBATMAN 0x00659110
void TrafficAnimSys_Configure(TWorldView *world, char *config) {
  NUFPAR *parser;
  VARIPTR old_buffer;
  VARIPTR old_end;
  i32 parsing;
  i32 i;
  i32 frame;
  TRAFFICANIM_s *animation;
  TMtx matrix;
  u16 room;
  f32 end_frame;
  world->trafficanim_sys = NULL;
  if (world->current_gscn == NULL) {
    return;
  }
  parser = NuFParCreateMem("Traffic", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  old_buffer = world->giz_buffer;
  old_end = world->buffer_end;
  TRAFFICANIMSYS_s *sys = (TRAFFICANIMSYS_s *)GameBufferAlloc(
      &world->giz_buffer, &world->buffer_end, 0x77e4);
  world->trafficanim_sys = sys;
  if (sys == NULL) {
    return;
  }
  parse_worldinfo = (TRAFFICWORLD_s *)world;
  parse_trafficanimsys = sys;
  memset(&reference_trafficanim, 0, sizeof(reference_trafficanim));
  NuFParPushCom(parser, TrafficAnim_ConfigKeywords);
  parsing = 0;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0) {
      continue;
    }
    if (parsing) {
      if (NuStrICmp(parser->word_buf, "traffic_end") == 0) {
        parsing = 0;
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (NuStrICmp(parser->word_buf, "traffic_start") == 0) {
      parsing = 1;
      memset(&reference_trafficanim, 0, sizeof(reference_trafficanim));
      reference_trafficanim.frame_interval = 15.0f;
      reference_trafficanim.rand_interval = 5.0f;
      reference_trafficanim.tfactor = 1.0f;
    }
  }
  NuFParPopCom(parser);
  NuFParDestroy(parser);
  if (parse_trafficanimsys->animation_count != 0) {
    animation = parse_trafficanimsys->animations;
    for (i = 0; i < parse_trafficanimsys->animation_count; ++i, ++animation) {
      if (animation->animation == NULL) {
        continue;
      }
      end_frame = NuAnimEndFrame_0070b990(animation->animation);
      *(f32 *)((char *)animation + 0x10) = end_frame;
      *(f32 *)((char *)animation + 0x20) =
          (f32)(((f64)end_frame - 1.0) * (1.0 / 256.0));
      for (frame = 0; frame < 256; ++frame) {
        EvalAnim(&animation->special,
                 (f32)((f32)frame * *(f32 *)((char *)animation + 0x20) + 1.0),
                 &matrix, 1);
        {
          f32 yo = animation->y_offset;
          matrix.m[3][1] = yo + matrix.m[3][1];
        }
        *((i8 *)animation + 0x38 + frame) = -1;
        room = NuPortalWhichRoom(world->current_gscn, &matrix.m[3][0]);
        if ((i16)room < 64) {
          if ((i16)room >= 0) {
            *((i8 *)animation + 0x38 + frame) = (i8)room;
          }
        }
      }
    }
  } else {
    world->giz_buffer = old_buffer;
    world->buffer_end = old_end;
    world->trafficanim_sys = NULL;
  }
  parse_trafficanimsys = NULL;
  parse_worldinfo = NULL;
}

struct NULISTHDR;
struct TrafficLink {
  i32 f0;
  i32 f4;
  TRAFFICANIM_s *anim;
  f32 time;
  u8 index;
};
TrafficLink *NuListGetHead(NULISTHDR *list);
TrafficLink *NuListGetNext(NULISTHDR *list, TrafficLink *node);
void NuListRemove(NULISTHDR *list, TrafficLink *node);
void NuListAppend(NULISTHDR *list, TrafficLink *node);
i32 qrand(void);
f32 NuRandFloat(void);
extern f32 FRAMETIME;

struct Unk659480Anim {
  f32 timer;
  char pad0[8 - 4];
  f32 base;
  f32 rand;
  char pad1[0x128 - 0x10];
  i8 count;
  char pad2[0x12c - 0x129];
  f32 next;
  char pad3[0x140 - 0x130];
};
struct Unk659480Link {
  i32 f0;
  i32 f4;
  Unk659480Anim *anim;
  f32 time;
  u8 index;
};
struct Unk659480Sys {
  char pad0[0x10];
  Unk659480Anim anims[1];
};
extern "C" void *memset(void *, int, unsigned int);

// STUB: LEGOBATMAN 0x00659480
void FUN_00659480(char *sys) {
  if (sys == NULL) {
    return;
  }
  NULISTHDR *freelist = (NULISTHDR *)(sys + 0x77d0);
  *(i32 *)(sys + 0x77d0) = 0;
  *(i32 *)(sys + 0x77d4) = 0;
  *(i32 *)(sys + 0x77d8) = 0;
  *(i32 *)(sys + 0x77dc) = 0;
  memset(sys + 0x50c0, 0, 10000);
  {
    char *n = sys + 0x50c0;
    for (i32 k = 500; k != 0; k--) {
      NuListAppend(freelist, (TrafficLink *)n);
      n += 0x14;
    }
  }
  Unk659480Anim *a = (Unk659480Anim *)(sys + 0x10);
  for (i32 i = 0; i < *(i8 *)(sys + 0x77e0); i++, a++) {
    f32 t = 0.0f;
    if (a->timer <= 0.0f) {
      do {
        if (a->count == 0)
          break;
        Unk659480Link *link = (Unk659480Link *)NuListGetHead(freelist);
        if (link == NULL)
          break;
        NuListRemove(freelist, (TrafficLink *)link);
        NuListAppend((NULISTHDR *)(sys + 0x77d8), (TrafficLink *)link);
        link->time = t;
        link->index = (u8)(qrand() % (0xffff / a->count + 1));
        link->anim = a;
        t = NuRandFloat() * (a->rand + a->rand) + (a->base - a->rand) + t;
      } while (a->timer > t);
    }
    a->next = NuRandFloat() * (a->rand + a->rand) + (a->base - a->rand);
  }
}

// STUB: LEGOBATMAN 0x006595f0
void FUN_006595f0(TRAFFICANIMSYS_s *sys) {
  if (sys == NULL) {
    return;
  }
  NULISTHDR *active = (NULISTHDR *)((char *)sys + 0x77d8);
  TrafficLink *link = NuListGetHead(active);
  while (link != NULL) {
    TrafficLink *next = NuListGetNext(active, link);
    TRAFFICANIM_s *anim = link->anim;
    f32 t = anim->tfactor * FRAMETIME * 60.0 + link->time;
    link->time = t;
    if (anim->lifetime < link->time) {
      NuListRemove(active, link);
      link->f0 = 0;
      NuListAppend((NULISTHDR *)((char *)sys + 0x77d0), link);
    }
    link = next;
  }
  TRAFFICANIM_s *anim = sys->animations;
  for (i32 i = 0; i < sys->animation_count; i++, anim++) {
    f32 st = anim->spawn_timer - anim->tfactor * FRAMETIME * 60.0;
    anim->spawn_timer = st;
    if (st <= 0.0f) {
      if (anim->vehicle_count != 0) {
        link = NuListGetHead((NULISTHDR *)((char *)sys + 0x77d0));
        if (link != NULL) {
          NuListRemove((NULISTHDR *)((char *)sys + 0x77d0), link);
          NuListAppend(active, link);
          link->time = 0.0f;
          link->index = (u8)(qrand() % (0xffff / anim->vehicle_count + 1));
          link->anim = anim;
        }
      }
      anim->spawn_timer =
          NuRandFloat() * (anim->rand_interval + anim->rand_interval) +
          (anim->frame_interval - anim->rand_interval);
    }
  }
}
