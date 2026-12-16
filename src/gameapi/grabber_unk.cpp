// gameapi/grabber_unk.cpp: Grabber_* (saga gizmos_grabber.cpp); file name
// unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00600790
static f32 NuSinApprox(i32 angle);

struct GRABBERSYS_s {
  u8 pad000[0x692];
  u8 active; // 0x692
};

// STUB: LEGOBATMAN 0x00600e90
// does not compile yet: C2065: 'WORLDINFO' : undeclared identifier
#if 0
// from saga-pc legogame/grabber.cpp
void Grabber_Configure(WORLDINFO *world, char *config) {
    nuhspecial_s special;
    NUFPAR *parser;
    u8 active;
    if (VehicleArea != 0 || (world->current_level->flags & (LEVEL_INTRO | LEVEL_MIDTRO | LEVEL_OUTRO)) != 0 || world->grabber != NULL) {
        return;
    }
    if (NuSpecialFind(world->current_gscn, &special, "grabber", 1) == 0) {
        return;
    }
    world->grabber = (GRABBER *)((world->giz_buffer.addr + 15) & ~15u);
    world->giz_buffer.void_ptr = world->grabber + 1;
    Grab_grabber = world->grabber;
    Grab_grabber->special = special;
    parser = NuFParCreateMem("grabbers", config, 0xffff);
    if (parser == NULL) {
        return;
    }
    NuFParPushCom(parser, GrabConfigData.keywords);
    active = 0;
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buffer_ptr, "grabber_start") == 0) {
                Grab_grabber->move_xy = 0;
                Grab_grabber->radius = 0.5f;
                Grab_grabber->speed = 1.0f;
                Grab_grabber->flags &= ~GRABBER_ROTATE;
                Grab_grabber->scale = 1.0f;
                Grab_grabber->invert_x = 0;
                Grab_grabber->flags |= GRABBER_SHADOW;
                Grab_grabber->character_id = GrabMachineId;
                active = 1;
            } else if (NuStrICmp(parser->word_buffer_ptr, "grabber_end") == 0) {
                break;
            } else if (active != 0) {
                NuFParInterpretWord(parser);
            }
        }
    }
    NuFParDestroy(parser);
    if (Grab_grabber->character_id != -1) {
        Grab_grabber->character_model = APICharacterLoaded(Grab_grabber->character_id);
    } else {
        Grab_grabber->character_model = NULL;
    }
    if (Grab_grabber->character_model != NULL) {
        NuSpecialSetVisibility(&Grab_grabber->special, 0);
    } else {
        NuSpecialSetVisibility(&Grab_grabber->special, 1);
        Grab_grabber->character_id = -1;
    }
    Grab_grabber->matrix = *NuSpecialGetDrawMtx(&Grab_grabber->special);
    if (world->current_level == DEATHSTARRESCUEA_LDATA) {
        Grab_grabber->matrix.m31 += GrabConfigData.level_y_offset;
    }
    PCByteCopy(&Grab_grabber->initial_position, &Grab_grabber->matrix.m30, sizeof(NUVEC));
    NuSpecialFind(world->current_gscn, &Grab_grabber->shadow_special, "grabber_shadow", 1);
    world->grabber->platform_id = -1;
}
#endif

// FUNCTION: LEGOBATMAN 0x00601280
i32 Grabber_IsActiveGrabber(GameObject_s *object) {
  GRABBERSYS_s *sys = WorldInfo_CurrentlyActive()->grabber_sys;
  if (sys == 0)
    return -1;
  if ((object->p54->p24->flags148 & 0x8000000) == 0)
    return -1;
  return sys->active != 0;
}

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00600830
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00600840
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00600860
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00600910
static void NuMtxRotateXInline(f32 *m, i32 a);

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

// The grabber being configured by the Grab_ keyword parsers.
struct GRABBER_s {
  u8 pad0[0x614];
  char grab_sound_effect[0x3c]; // 0x614
  f32 scale;                    // 0x650
  f32 speed;                    // 0x654
  f32 radius;                   // 0x658
  u8 pad65c[0x674 - 0x65c];
  i32 grab_effect; // 0x674
  u8 pad678[0x67c - 0x678];
  i16 character; // 0x67c
  u8 pad67e[0x680 - 0x67e];
  i16 min_rot;     // 0x680
  i16 max_rot;     // 0x682
  i16 rot_min_cur; // 0x684
  i16 rot_max_cur; // 0x686
  u8 pad688[0x68c - 0x688];
  i16 start_ang; // 0x68c
  u8 pad68e[0x68f - 0x68e];
  u8 move;     // 0x68f, 1 = zy, 2 = x
  u8 invert_x; // 0x690
  u8 pad691[0x692 - 0x691];
  u8 active;       // 0x692
  u8 show_grabber; // 0x693
  union {
    u32 flags; // 0x694
    struct {
      u32 flags_lo : 4;
      u32 rotate : 1; // 0x10
    } bits;
  };
  i16 sfx[7]; // 0x698: idle, move, down, grab, drop, up, magnetattach
};

// GLOBAL: LEGOBATMAN 0x00aca69c
extern GRABBER_s *Grab_grabber;

// FUNCTION: LEGOBATMAN 0x006009e0
void Grab_radius(NUFPAR *parser) {
  Grab_grabber->radius = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a00
void Grab_speed(NUFPAR *parser) {
  Grab_grabber->speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a20
void Grab_rotate(NUFPAR *parser) {
  Grab_grabber->bits.rotate = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a50
void Grab_scale(NUFPAR *parser) {
  Grab_grabber->scale = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a70
void Grab_move_zy(NUFPAR *parser) { Grab_grabber->move = 1; }

// FUNCTION: LEGOBATMAN 0x00600a80
void Grab_move_x(NUFPAR *parser) { Grab_grabber->move = 2; }

// FUNCTION: LEGOBATMAN 0x00600a90
void Grab_invert_x(NUFPAR *parser) { Grab_grabber->invert_x = 1; }

// FUNCTION: LEGOBATMAN 0x00600ae0
void Grab_shadow(NUFPAR *parser) {
  Grab_grabber->flags |= 0x20;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    Grab_grabber->flags &= ~0x20;
}

// FUNCTION: LEGOBATMAN 0x00600c40
void Grab_hide_grabber(NUFPAR *parser) { Grab_grabber->show_grabber = 0; }

// FUNCTION: LEGOBATMAN 0x00600c60
void Grab_can_bounce_heavy(NUFPAR *parser) { Grab_grabber->flags |= 0x100; }

// FUNCTION: LEGOBATMAN 0x00600c70
void Grab_seek_to_plug(NUFPAR *parser) { Grab_grabber->flags |= 0x80; }

// FUNCTION: LEGOBATMAN 0x00600c80
void Grab_magnet(NUFPAR *parser) { Grab_grabber->flags |= 0x800; }

// FUNCTION: LEGOBATMAN 0x00600c90
void Grab_crane(NUFPAR *parser) { Grab_grabber->flags |= 0x200; }

// FUNCTION: LEGOBATMAN 0x00600ca0
void Grab_not_active(NUFPAR *parser) { Grab_grabber->active = 0; }

// GLOBAL: LEGOBATMAN 0x00ad6900
extern i32 (*g_unk00ad6900)(char *name);

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
i32 FindGameDebris(void *debris_sys, char *name);
int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00600aa0
void Grab_character(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->character = g_unk00ad6900(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00600b30
void Grab_minrot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    Grab_grabber->min_rot = (NuAToI(parser->word_buf) << 16) / 360;
    Grab_grabber->rot_min_cur = Grab_grabber->min_rot;
  }
}

// FUNCTION: LEGOBATMAN 0x00600b90
void Grab_maxrot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    Grab_grabber->max_rot = (NuAToI(parser->word_buf) << 16) / 360;
    Grab_grabber->rot_max_cur = Grab_grabber->max_rot;
  }
}

// FUNCTION: LEGOBATMAN 0x00600bf0
void Grab_start_ang(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->start_ang = (NuAToI(parser->word_buf) << 16) / 360;
}

// FUNCTION: LEGOBATMAN 0x00600c50
void Grab_can_bounce(NUFPAR *parser) { Grab_grabber->flags |= 0x40; }

// FUNCTION: LEGOBATMAN 0x00600cb0
void Grab_swapblowup(NUFPAR *parser) { Grab_grabber->flags |= 0x400; }

// FUNCTION: LEGOBATMAN 0x00600cc0
void Grab_grabeffect(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->grab_effect =
        FindGameDebris(WorldInfo_CurrentlyLoading()->p138, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00600d00
void Grab_grabsoundeffect(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    NuStrCpy(Grab_grabber->grab_sound_effect, parser->word_buf);
}

i32 GetSfxId(char *name);

// FUNCTION: LEGOBATMAN 0x00600d30
void Grab_sfx(NUFPAR *parser) {
  i16 *sfx = 0;
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "idle") == 0)
      sfx = &Grab_grabber->sfx[0];
    else if (NuStrICmp(parser->word_buf, "move") == 0)
      sfx = &Grab_grabber->sfx[1];
    else if (NuStrICmp(parser->word_buf, "down") == 0)
      sfx = &Grab_grabber->sfx[2];
    else if (NuStrICmp(parser->word_buf, "grab") == 0)
      sfx = &Grab_grabber->sfx[3];
    else if (NuStrICmp(parser->word_buf, "drop") == 0)
      sfx = &Grab_grabber->sfx[4];
    else if (NuStrICmp(parser->word_buf, "up") == 0)
      sfx = &Grab_grabber->sfx[5];
    else if (NuStrICmp(parser->word_buf, "magnetattach") == 0)
      sfx = &Grab_grabber->sfx[6];
    if (sfx != 0 && NuFParGetWord(parser) != 0)
      *sfx = GetSfxId(parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x00600e80
void Grab_drop_when_disabled(NUFPAR *parser) { Grab_grabber->flags |= 0x1000; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_grabber_unk(f32 *v, f32 a, i32 i) {
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_grabber_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00600910(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
}

struct Unk00601460Mtx {
  u32 m[16];
};
struct Unk00601460Sub {
  char pad0[0x14];
  i32 f14;
};
struct Unk00601460 {
  char pad0[0x40];
  Unk00601460Mtx mtx;
  char pad1[0x5b0 - 0x80];
  Unk00601460Sub *sub5b0;
  char pad2[0x694 - 0x5b4];
  u8 flags694;
};
extern Unk00601460Mtx numtx_identity;

struct GrabberTerrainView {
  char pad0[0x660];
  f32 f660;
  char pad664[4];
  f32 f668;
  char pad66c[0x678 - 0x66c];
  u16 a678;
  u16 a67a;
  char pad67c[0x694 - 0x67c];
  u32 flags694;
};
struct ClimbTypeEnt {
  u32 flags;
  char pad4[0x18];
};
extern ClimbTypeEnt ClimbTypes[];
extern f32 g_unk009ca98c;
extern f32 ShadNorm[];
f32 GameShadow(void *object, nuvec_s *position, f32 probe_height, i32 flag);
extern "C" i32 ShadowInfo(void);
void NewTerrPlatformsOff(void);
void FindAnglesZX(void *normal, u16 *x_rotation, u16 *z_rotation);

// FUNCTION: LEGOBATMAN 0x006012c0
static i32 Grabber_Terrain(GrabberTerrainView *g, nuvec_s *pos, i32 off) {
  f32 p[3];
  p[0] = pos->x;
  p[1] = pos->y + 0.25;
  p[2] = pos->z;
  if (off != 0)
    NewTerrPlatformsOff();
  f32 h = GameShadow(0, (nuvec_s *)p, g_unk009ca98c, -1);
  if (h != 2000000.0) {
    u32 idx = ShadowInfo();
    if (idx <= 0x1f) {
      ClimbTypeEnt *c = &ClimbTypes[idx];
      if ((c->flags & 0x200) || (g->flags694 & 0x200)) {
        g->f660 = h;
        FindAnglesZX(ShadNorm, &g->a678, &g->a67a);
        if (c->flags & 2) {
          g->f668 = h;
        } else {
          g->f668 = 2000000.0f;
        }
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00601460
void *FUN_00601460(Unk00601460 *p, Unk00601460Mtx *out) {
  if (p->sub5b0 != 0 && (p->flags694 & 1) && p->sub5b0->f14 != 0) {
    if (out != 0) {
      *out = p->mtx;
    }
    return (char *)p + 0x70;
  }
  if (out != 0) {
    *out = numtx_identity;
  }
  return (char *)p + 0x58c;
}

// GLOBAL: LEGOBATMAN 0x00852224
extern f32 g_unk00852224;

struct Unk601a40Sub {
  char pad0[0x24];
  struct Unk601a40Sub2 *sub24;
};
struct Unk601a40Sub2 {
  char pad0[0x148];
  u32 flags148;
};
struct Unk601a40Obj {
  char pad0[0x54];
  Unk601a40Sub *sub54;
  char pad58[0x1fc - 0x58];
  u32 flags1fc;
  char pad200[0x1648 - 0x200];
};
extern Unk601a40Obj *g_unk009ca220;
extern Unk601a40Obj *g_unk00ab364c;
extern i32 g_unk00ab3648;

int NuStrCpy(char *dst, const char *src);
void NuStrCat(char *dst, const char *src);
void GizmoActivate(void *gizmo_sys, void *gizmo, i32 active, i32 b);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b,
                      i32 c);
void GizmoBlowup_SetVisibility(void *blowup, i32 visible);
extern i32 blowup_gizmotype_id;
extern const char g_unk0086b268[];

struct Unk6014c0Mtx {
  f32 m[16];
};
struct Unk6014c0Blow {
  Unk6014c0Mtx mtx;
  char pad40[0x60];
  u32 flags;
  char pad04[0xb0 - 0xa4];
  char *pb0;
};
struct Unk6014c0Part {
  Unk6014c0Mtx mtx;
  char pad40[0xa4 - 0x40];
  f32 x, y, z;
  char pad0b0[0x21a - 0xb0];
  u8 flags21a;
  char pad21b[5];
  Unk6014c0Blow *blowup;
};
struct Unk6014c0Gizmo {
  Unk6014c0Blow *blowup;
};
struct Unk6014c0Grab {
  char pad0[0x694];
  u32 flags;
};
struct Unk6014c0World {
  char pad0[0x2b0c];
  void *gizmo_sys;
  char pad2b10[0x4800 - 0x2b10];
  Unk6014c0Grab *grabber;
};

// STUB: LEGOBATMAN 0x006014c0
void PartStop_Grabber(Unk6014c0Part *part) {
  Unk6014c0World *world = (Unk6014c0World *)WorldInfo_CurrentlyActive();
  Unk6014c0Blow *blowup = part->blowup;
  if (blowup != 0) {
    u32 f = part->flags21a & 1;
    Unk6014c0Mtx mtx = part->mtx;
    if (f) {
      char name[32] = "";
      NuStrCpy(name, blowup->pb0 + 0xdc);
      NuStrCat(name, "_swap1");
      Unk6014c0Gizmo *gizmo = (Unk6014c0Gizmo *)GizmoFindByName(
          (GIZMOSYS_s *)world->gizmo_sys, blowup_gizmotype_id, name);
      if (gizmo != 0) {
        Unk6014c0Blow *nb = gizmo->blowup;
        GizmoActivate(world->gizmo_sys, gizmo, 1, 0);
        GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
        GizmoBlowup_SetVisibility(blowup, 0);
        mtx.m[12] = part->x;
        mtx.m[13] = part->y;
        mtx.m[14] = part->z;
        blowup = nb;
      }
    }
    blowup->flags |= 0x10000;
    blowup->mtx = mtx;
    u32 g = world->grabber->flags;
    u32 cur = blowup->flags;
    if (!(g & 0x40) && !(g & 0x100)) {
      blowup->flags = cur | 0x800000;
    }
    GizmoBlowup_SetVisibility(blowup, 1);
  }
}

struct Unk601750Hit {
  char pad0[0x10];
  f32 x10;
  f32 y14;
  f32 z18;
  char pad1c[0x40 - 0x1c];
  f32 f40;
};
struct Unk601750Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x80 - 0x3c];
  nuvec_s vel;
  char pad8c[0xe8 - 0x8c];
  f32 fe8;
  char padec[0x220 - 0xec];
  char *p220;
};
extern f32 g_unk008510bc;
extern f32 g_unk0085d328;
extern f32 g_unk00962c44;
extern f32 g_unk00962db0;
void FUN_005c1d80(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
                  i32 h);
Unk601750Hit *FUN_0066e8b0(void *list, nuvec_s *pos, f32 *out_dist, i32 filter,
                           u32 mask, void *only);
extern "C++" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// STUB: LEGOBATMAN 0x00601750
void FUN_00601750(Unk601750Obj *obj, f32 dt) {
  char *info = obj->p220;
  nuvec_s *pos = &obj->pos;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  nuvec_s probe = *pos;
  f32 dist;
  nuvec_s tmp;
  probe.y = probe.y - 0.4;
  FUN_005c1d80(&probe, g_unk008510bc, 0, 0, 0, 0, 0, g_unk0085d328, 1);
  f32 ground = GameShadow(0, pos, 1.0f, 0);
  nuvec_s probe2 = *pos;
  probe2.y = ground;
  Unk601750Hit *hit = FUN_0066e8b0(world->plug_sys, &probe2, &dist, 1,
                                   *(u16 *)(info + 0xaa), 0);
  if (hit != 0) {
    if (dist < hit->f40 * hit->f40 * g_unk00962c44) {
      obj->vel.x += (hit->x10 - pos->x) * g_unk00962db0 * dt;
      obj->vel.z += dt * ((hit->z18 - pos->z) * g_unk00962db0);
      NuVecAdd(&tmp, &obj->vel, pos);
    }
  }
  pos->x += obj->vel.x * dt;
  obj->pos.y += dt * obj->vel.y;
  obj->vel.y += obj->fe8 * dt;
  obj->pos.z += obj->vel.z * dt;
}

// FUNCTION: LEGOBATMAN 0x00601a40
Unk601a40Obj *Unk_FindGrabbed(void) {
  Unk601a40Obj *o;
  i32 i;
  if (g_unk009ca220 != 0) {
    if ((g_unk009ca220->flags1fc & 1) && (g_unk009ca220->flags1fc & 0x1000)) {
      return g_unk009ca220;
    }
    g_unk009ca220 = 0;
  }
  o = g_unk00ab364c;
  for (i = 0; i < g_unk00ab3648; i++, o++) {
    if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) &&
        (o->sub54->sub24->flags148 & 0x8000000)) {
      g_unk009ca220 = o;
      return o;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00601f70
void Unk00601f70(char *a, char *b) {
  if (a && b) {
    char *p = *(char **)(a + 0x4800);
    if (p) {
      *(f32 *)(b + 0x2810) = *(f32 *)(p + 0x58c);
      *(f32 *)(b + 0x2814) = *(f32 *)(p + 0x584);
      *(f32 *)(b + 0x2818) = *(f32 *)(p + 0x594);
      *(u8 *)(b + 0x281c) = *(u8 *)(p + 0x692);
      *(u8 *)(b + 0x281d) = *(u8 *)(p + 0x693);
    } else {
      *(f32 *)(b + 0x2814) = g_unk00852224;
    }
  }
}

// STUB: LEGOBATMAN 0x00601fe0
// does not compile yet: C2065: 'GRABBER' : undeclared identifier
#if 0
// from saga-pc legogame/grabber.cpp
void Grabber_SetVictimPos(GRABBER *grabber) {
    GAMEOBJECT *victim;
    NUVEC position;
    NUVEC start;
    f32 fraction;

    victim = grabber->victim;
    if (victim == NULL) {
        return;
    }
    position = *Grabber_GetGrabPos(grabber, NULL);
    if (grabber->character_id == GrabMagnetId) {
        fraction = victim->player.context_timer / victim->player.context_duration;
        start = victim->player.external_force;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        grabber->victim->position.x = start.x + (position.x - start.x) * fraction;
        grabber->victim->position.y = start.y + (position.y - start.y) * fraction;
        grabber->victim->position.z = start.z + (position.z - start.z) * fraction;
        victim = grabber->victim;
        victim->position.x -= NU_SIN_LUT(victim->movement_angle) * victim->bounds_half_height * fraction;
        victim = grabber->victim;
        victim->position.z -= NU_COS_LUT(victim->movement_angle) * victim->bounds_half_height * fraction;
        if (grabber->victim->player.context_phase == 0 && fraction == 1.0f) {
            PlaySfx("imp_C3PO_magnet", &position);
            grabber->victim->player.context_phase = 1;
        }
    } else if (victim->player.context_animation == ACTION_FALL) {
        victim->position.x = position.x - NU_SIN_LUT(victim->movement_angle) * victim->bounds_half_height;
        grabber->victim->position.y = position.y;
        victim = grabber->victim;
        victim->position.z = position.z - NU_COS_LUT(victim->movement_angle) * victim->bounds_half_height;
    } else {
        victim->position = position;
    }
    grabber->victim->flags_ef0 &= ~0x2000000;
    grabber->victim->ai_update_position = grabber->victim->position;
}
#endif

#ifndef NULL
#define NULL 0
#endif
struct GRVObstacle {
  char pad0[0x34];
  void *anim_set;
};
struct GRVGizmo {
  GRVObstacle *obstacle;
};
struct GRVVictim {
  char pad0[0x9db];
  u8 b9db;
};
struct GRVLevelProg {
  char pad0[0x2810];
  f32 x;
  f32 y;
  f32 z;
  u8 b281c;
  u8 b281d;
};
struct GRVLevelEnt {
  char pad0[0x2800];
  u32 flags;
  char padend[0x2e90 - 0x2804];
};
struct GRVV3 {
  u32 a, b, c;
};
struct GRVObj {
  char pad0[0xd8];
  i8 b;
};
struct GRVWorldPtr {
  char pad0[0x12c];
  GRVObj *obj;
};
struct GRD;
struct GRV {
  char pad0[0x580];
  f32 ix, iy, iz;
  f32 gx, gy, gz;
  f32 vx, vy, vz;
  f32 tx, ty, tz;
  char pad5b0[4];
  char anim[0x5fc - 0x5b4];
  char special[0x634 - 0x5fc];
  GRVVictim *victim;
  GRVObstacle *act;
  GRVObstacle *dir[4];
  void *blowup;
  char pad650[0x660 - 0x650];
  f32 floor_h;
  char pad664[4];
  f32 shadow_h;
  char pad66c[4];
  f32 timer;
  char pad674[0x67e - 0x674];
  i16 plat;
  char pad680[0x688 - 0x680];
  u16 tyaw;
  u16 yaw;
  char pad68c[2];
  u8 state;
  char pad68f[3];
  u8 b692;
  u8 b693;
  u32 flags;
};
struct GRVWorld {
  char pad0[0x12c];
  GRVObj *obj;
  char pad130[4];
  GRVLevelProg *level_progress;
  char pad138[0x2964 - 0x138];
  void *terrain;
  char pad2968[0x2b0c - 0x2968];
  GIZMOSYS_s *gizmo_sys;
  char pad2b10[0x4800 - 0x2b10];
  GRV *grabber;
};
extern i32 obstacle_gizmotype_id;
extern GRVWorldPtr *WORLD;
extern GRVLevelEnt *LevelProgressData;
void ResetAnimPacket(void *packet, i32 animation);
i32 NuSpecialGetInstanceix(void *handle);
i32 FindPlatInst(i32 instance);

__declspec(noinline) static void Grabber_SetVictimPos(GRV *g) {
  g->timer = 1.0f;
}

#define GRV_PAD(slot, name)                                                    \
  gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, name);      \
  if (gizmo != NULL) {                                                         \
    grabber->slot = ((GRVGizmo *)gizmo)->obstacle;                             \
    if (grabber->slot != NULL && grabber->slot->anim_set == NULL) {            \
      grabber->slot = NULL;                                                    \
    }                                                                          \
  } else {                                                                     \
    grabber->slot = NULL;                                                      \
  }

// FUNCTION: LEGOBATMAN 0x00602270
void Grabber_Reset(GRVWorld *world) {
  GRV *grabber;
  GIZMO_s *gizmo;

  grabber = world->grabber;
  if (grabber == NULL) {
    return;
  }
  GRV_PAD(act, "pad_drop")
  GRV_PAD(dir[0], "pad_n")
  GRV_PAD(dir[1], "pad_s")
  GRV_PAD(dir[2], "pad_e")
  GRV_PAD(dir[3], "pad_w")
  grabber->gy = grabber->iy;
  if (world->level_progress != NULL && world->level_progress->y != 2000000.0f) {
    grabber->gx = world->level_progress->x;
    grabber->gz = world->level_progress->z;
  } else {
    grabber->gx = grabber->ix;
    grabber->gz = grabber->iz;
  }
  grabber->shadow_h = grabber->floor_h = 2000000.0f;
  ResetAnimPacket(&grabber->anim, -1);
  grabber->state = 0;
  if (grabber->victim != NULL) {
    Grabber_SetVictimPos(grabber);
    grabber->victim->b9db = 0xff;
  }
  grabber->victim = NULL;
  grabber->blowup = NULL;
  Grabber_Terrain((GrabberTerrainView *)grabber, (nuvec_s *)&grabber->gx, 1);
  grabber->flags &= 0xfffffffa;
  grabber->timer = grabber->tx = grabber->ty = grabber->tz = 0.0f;
  grabber->yaw = 0;
  grabber->tyaw = 0;

  *(GRVV3 *)&grabber->vx = *(GRVV3 *)&grabber->tx;
  if (LevelProgressData[WORLD->obj->b].flags & 2) {
    grabber->b692 = ((GRVLevelProg *)&LevelProgressData[WORLD->obj->b])->b281c;
    grabber->b693 = ((GRVLevelProg *)&LevelProgressData[WORLD->obj->b])->b281d;
  }
  if (world->terrain != NULL) {
    grabber->plat = (i16)FindPlatInst(NuSpecialGetInstanceix(grabber->special));
  }
}

struct GRDMtx {
  f32 m0;
  f32 m1;
  f32 m2;
  f32 m3;
  f32 m4;
  f32 m5;
  f32 m6;
  f32 m7;
  f32 m8;
  f32 m9;
  f32 m10;
  f32 m11;
  f32 m12;
  f32 m13;
  f32 m14;
  f32 m15;
};
void PlaySfx(char *name, nuvec_s *pos);
struct GRDVictim {
  char pad0[0x68];
  f32 vx, vy, vz;
  char pad74[0x9d9 - 0x74];
  u8 b9d9;
  char pad9da[1];
  u8 b9db;
};
struct GRDBlowupType {
  char pad0[0xb0];
  char *special;
};
struct GRDCarried {
  char pad0[0x14];
  u32 f14;
};
struct GRD {
  char pad0[0x58c];
  f32 gx, gy, gz;
  char pad598[0x5b0 - 0x598];
  GRDCarried *carried;
  char pad5b4[0x634 - 0x5b4];
  GRDVictim *victim;
  char pad638[0x64c - 0x638];
  GRDBlowupType *blowup;
  char pad650[0x694 - 0x650];
  u32 flags;
};
struct GRDPart {
  char pad0[0x220];
  void *blowup;
};
struct GRDAddPart {
  GRDMtx *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc;
  u32 pad10;
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  void *special;
  u32 pad28;
  u32 flags;
  u32 pad30;
  void *fn34;
  u32 pad38;
  void *fn3c;
  u32 pad40;
  void *fn44;
  u32 pad48;
  u32 pad4c;
  void *fn50;
  u32 pad_54;
  u32 pad_58;
  u32 pad_5c;
  u32 pad_60;
  u32 pad_64;
  u32 pad_68;
  u32 pad_6c;
  u32 pad_70;
  u32 pad_74;
  u32 pad_78;
  u32 pad_7c;
  u32 pad_80;
  u32 pad_84;
  u32 pad_88;
  u32 pad_8c;
  u32 pad_90;
  u32 pad_94;
  u32 pad_98;
  f32 time_step;
  u32 pad_a0;
  u32 pad_a4;
  u32 pad_a8;
  u32 pad_ac;
  u32 pad_b0;
  f32 fade_time;
  u32 pad_b8;
  u32 pad_bc;
  u32 pad_c0;
  u32 pad_c4;
  u32 pad_c8;
  u32 pad_cc;
  u32 pad_d0;
  u8 bd4;
  u8 padd5;
  u8 padd6;
  u8 padd7;
};
extern GRDAddPart Default_ADDPART;
extern f32 FRAMETIME;
void FUN_006014c0(void);
void FUN_00601630(void);
void FUN_006018d0(void);
GRDPart *AddPart(GRDAddPart *params);
void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);

// FUNCTION: LEGOBATMAN 0x00602540
void Grabber_Drop(GRD *grabber, nuvec_s *previous) {
  nuvec_s centre;
  GRDAddPart params;
  GRDMtx matrix;
  nuvec_s velocity;
  GRDPart *part;
  nuvec_s *pos;

  grabber->flags |= 2;
  if (grabber->victim != NULL) {
    if ((grabber->flags & 0x800) && grabber->victim->b9d9 != 0) {
      PlaySfx("imp_C3PO_magnet_drop",
              (grabber->carried != NULL && (grabber->flags & 1) &&
               grabber->carried->f14 != 0)
                  ? (nuvec_s *)((char *)grabber + 0x70)
                  : (nuvec_s *)&grabber->gx);
    }
    Grabber_SetVictimPos((GRV *)grabber);
    grabber->victim->vx = (grabber->gx - previous->x) / FRAMETIME * 0.5;
    if (grabber->flags & 0x800) {
      grabber->victim->vy = -1.0f;
    }
    grabber->victim->vz = (grabber->gz - previous->z) / FRAMETIME * 0.5;
    grabber->victim->b9db = 0xff;
    grabber->victim = NULL;
  } else if (grabber->blowup != NULL) {
    params = Default_ADDPART;
    matrix = *(GRDMtx *)((char *)grabber + 0x540);
    pos = (grabber->carried != NULL && (grabber->flags & 1) &&
           grabber->carried->f14 != 0)
              ? (nuvec_s *)((char *)grabber + 0x70)
              : (nuvec_s *)&grabber->gx;
    *(nuvec_s *)&matrix.m12 = *pos;
    matrix.m13 += *(f32 *)((char *)grabber + 0x664);
    params.matrix = &matrix;
    velocity.x = (grabber->gx - previous->x) / FRAMETIME * 0.5;
    velocity.y = -0.1f;
    velocity.z = (grabber->gz - previous->z) / FRAMETIME * 0.5;
    params.velocity = &velocity;
    NuSpecialGetRadius(grabber->blowup->special + 0x30, &centre,
                       &params.start_radius);
    params.end_radius = params.start_radius;
    params.gravity = -6.0f;
    params.special = grabber->blowup->special + 0x30;
    if (grabber->flags & 0x400) {
      params.bd4 |= 1;
    }
    if (grabber->flags & 0x40) {
      params.flags = 0x291;
      params.fade_time = 10.0f;
      params.fn50 = (void *)FUN_006014c0;
    } else {
      params.flags = 0x311;
      if (grabber->flags & 0x100) {
        params.fade_time = 10.0f;
        params.fn50 = (void *)FUN_006014c0;
      } else {
        params.fade_time = 3.0f;
        params.fn44 = (void *)FUN_00601630;
      }
    }
    if ((grabber->flags & 0x80)) {
      params.fn34 = (void *)FUN_00601750;
      params.fn3c = (void *)FUN_006018d0;
    }
    params.time_step = FRAMETIME;
    part = AddPart(&params);
    if (part != NULL) {
      part->blowup = grabber->blowup;
      if (grabber->flags & 0x40) {
        *(f32 *)((char *)part + 0xec) = 0.35f;
      }
    }
    grabber->blowup = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00603a20
void Unk_00603a20(void) {}
