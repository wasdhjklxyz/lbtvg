// gameapi/faders_unk.cpp: placed by tools/new.py; file name unproven
// (saga keeps it in legoapi/render/light/faders.cpp).

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00655770
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

struct FADER_s {
  nuhspecial_s special;         // 0x00
  nuhspecial_s while_animating; // 0x0c
  nuhspecial_s draw_at;         // 0x18
  u8 flags;                     // 0x24
  u8 pad25[3];
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
void NuFParDestroy(NUFPAR *parser);

// from saga legoapi/render/light/faders.cpp
// STUB: LEGOBATMAN 0x00655790
// logic matches; regalloc differs (orig keeps &fader->draw_at as a second
// induction variable in esi and spills fader).
void Faders_Configure(WORLDINFO_s *world, char *config) {
  world->faders = NULL;
  world->fader_count = 0;
  if (world->scn140 == NULL)
    return;
  NUFPAR *parser = NuFParCreateMem("faders", config, 0xffff);
  if (parser == NULL)
    return;
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->faders = (FADER_s *)world->buf104.addr;
  FADER_s *fader = world->faders;
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "fader") != 0)
      continue;
    fader->special.scene = NULL;
    fader->special.special = NULL;
    fader->special.display_special = NULL;
    fader->while_animating.scene = NULL;
    fader->while_animating.special = NULL;
    fader->while_animating.display_special = NULL;
    fader->draw_at.scene = NULL;
    fader->draw_at.special = NULL;
    fader->draw_at.display_special = NULL;
    fader->flags &= ~1;
    if (NuFParGetWord(parser) == 0 ||
        NuSpecialFind(world->scn140, &fader->special, parser->word_buf, 1) == 0)
      continue;
    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "while_animating") == 0) {
        if (NuFParGetWord(parser) != 0)
          NuSpecialFind(world->scn140, &fader->while_animating,
                        parser->word_buf, 1);
      } else if (NuStrICmp(parser->word_buf, "draw_at") == 0) {
        if (NuFParGetWord(parser) != 0)
          NuSpecialFind(world->scn140, &fader->draw_at, parser->word_buf, 1);
      } else if (NuStrICmp(parser->word_buf, "fade_up") == 0) {
        fader->flags &= ~1;
      }
    }
    ++fader;
    ++world->fader_count;
  }
  NuFParDestroy(parser);
  if (world->fader_count > 0)
    world->buf104.addr = ((u32)fader + 3) & ~3;
  else
    world->faders = NULL;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_faders_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct Unk00655990Obj {
  char pad0[0x51a8];
  char *specials;
  i32 count;
};
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// FUNCTION: LEGOBATMAN 0x00655990
void HideAllFaderSpecials(Unk00655990Obj *obj) {
  if (obj->specials != 0) {
    for (i32 i = 0; i < obj->count; i++) {
      NuSpecialSetVisibility(obj->specials + i * 0x28, 0);
    }
  }
}

struct Unk006559e0Cam {
  u8 pad0[0x30];
  nuvec_s pos;
};
extern Unk006559e0Cam *pNuCam;
i32 NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
f32 NuSpecialGetAnimPos(nuhspecial_s *sp);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// STUB: LEGOBATMAN 0x006559e0
void DrawFaders(WORLDINFO_s *world) {
  FADER_s *fader = world->faders;
  i32 i;
  if (fader == NULL) {
    return;
  }
  for (i = 0; i < world->fader_count; ++i, ++fader) {
    nuhspecial_s *sp;
    if (NuSpecialExistsFn(&fader->draw_at) != 0) {
      sp = &fader->draw_at;
    } else {
      sp = &fader->special;
    }
    numtx_s matrix = *NuSpecialGetDrawMtx(sp);
    f32 alpha;
    if (NuSpecialExistsFn(&fader->while_animating) != 0) {
      alpha = 1.0f - NuSpecialGetAnimPos(&fader->while_animating);
      if (fader->flags & 1) {
        alpha = 1.0f - alpha;
      }
    } else {
      f32 distance =
          NuVecDist((nuvec_s *)((u8 *)&matrix + 0x30), &pNuCam->pos, NULL);
      if (distance < 0.5f) {
        continue;
      }
      if (distance < 2.0f) {
        alpha = (f32)((distance - 0.5) / 1.5);
      } else {
        alpha = 1.0f;
      }
    }
    if (alpha > 0.0f) {
      NuSpecialDrawAtAlpha(&fader->special, &matrix, alpha);
    }
  }
}
