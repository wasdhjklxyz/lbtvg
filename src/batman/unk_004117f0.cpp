// batman/unk_004117f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004117f0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00411810
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00411860
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004117f0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  NuVec4Set(v, a, a, a, a);
}

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern u16 DAT_009618fc;

// FUNCTION: LEGOBATMAN 0x00414f80
void BuildObjectStateFlags(void *obj) {
  void *s = UAT(obj, 0x54, void *);
  void *d = UAT(obj, 0x50, void *);
  UAT(obj, 0x48c, u32) = UAT(s, 0x40, u32) | 0x22000040;
  if (UAT(UAT(d, 0xc, void *), 0x220, i32) != 0 &&
      UAT(UAT(d, 0xc, void *), 0x224, i32) != 0) {
    if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x80000)
      UAT(obj, 0x48c, u32) |= 0x40000;
    else
      UAT(obj, 0x48c, u32) |= 0x80000;
  }
  void *c = UAT(d, 0xc, void *);
  if (UAT(c, 0x228, i32) != 0 && UAT(c, 0x22c, i32) != 0 &&
      UAT(c, 0x230, i32) != 0)
    UAT(obj, 0x48c, u32) |= 0x400000;
  if (UAT(UAT(d, 0xc, void *), 0x338, i32) != 0)
    UAT(obj, 0x48c, u32) |= 0x100000;
  if (UAT(UAT(d, 0xc, void *), 0x18, i32) != 0)
    UAT(obj, 0x48c, u32) |= 1;
  if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x400000)
    UAT(obj, 0x48c, u32) |= 0x20;
  if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x40000000)
    UAT(obj, 0x48c, u32) |= 2;
  void *p = UAT(obj, 0x1144, void *);
  if (p != 0)
    UAT(obj, 0x48c, u32) |= UAT(p, 0x44, u32);
  if (UAT(UAT(s, 0x24, void *), 0x144, u32) & 0x40000)
    UAT(obj, 0x48c, u32) |= 4;
  u32 f = UAT(obj, 0x1f8, u32);
  if (f & 1)
    UAT(obj, 0x48c, u32) |= 0x100;
  else if (!(f & 4))
    UAT(obj, 0x48c, u32) |= 0x80;
  UAT(obj, 0x48c, u32) |= 0x1000;
  if (UAT(s, 4, u32) & 0x40000) {
    u32 g = UAT(obj, 0x48c, u32);
    g |= 0x10;
    UAT(obj, 0x48c, u32) = g;
  }
  if (UAT(s, 4, u32) & 0x100000)
    UAT(obj, 0x48c, u32) |= 8;
  if (UAT(s, 4, u32) & 0x2000)
    UAT(obj, 0x48c, u32) |= 0x10000;
  if ((UAT(s, 4, u8) & 0x88) != 0 ||
      (UAT(UAT(s, 0x24, void *), 0x13c, u8) & 0x40) != 0)
    UAT(obj, 0x48c, u32) |= 0x8000;
  if (UAT(obj, 0x24c, u8) != 0xff)
    UAT(obj, 0x48c, u32) |= 0x20000;
  if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x4000000)
    UAT(obj, 0x48c, u32) |= 0x800000;
  u16 idx = DAT_009618fc;
  if ((short)idx != -1 && UAT(UAT(d, 0xc, void *), (short)idx * 4, i32) != 0)
    UAT(obj, 0x48c, u32) |= 0x1000000;
}

extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0, LEGO_AIPATHCNX_VARIANT_FLAG1;
extern u32 LEGO_AIPATHCNX_BLOCKAGE, LEGO_AIPATHCNX_WALLSHUFFLE;
extern u32 LEGO_AIPATHCNX_JUMP, LEGO_AIPATHCNX_FORGOODIES,
    LEGO_AIPATHCNX_FORBADDIES;
extern u32 LEGO_AIPATHCNX_BIGJUMP, LEGO_AIPATHCNX_REQUIRESPERMISSION;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK, LEGO_AIPATHCNX_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_DONT_JUMP_NOW, LEGO_AIPATHCNX_UNK1000000,
    LEGO_AIPATHCNX_UNK8, LEGO_AIPATHCNX_UNK2000000;
extern u32 g_unkac74ec;
void AISysClearAllPathCnxTypes(void);
void AISysRegisterDefaultPathCnxTypes(void);
void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag,
                              void *context, u32 flags);
void SetUnk00ad6954(i32 v);
void SetUnk00ad6958(i32 v);
void Batman_PathCnxCallback(void);
void Batman_PreparingForSpecialMove(void);
void Batman_MidSpecialMove(void);

// FUNCTION: LEGOBATMAN 0x004154e0
void Batman_GameAISysInit(void) {
  AISysClearAllPathCnxTypes();
  AISysRegisterDefaultPathCnxTypes();
  AISysRegisterPathCnxType("Link With Jump", "Jump", 0x1,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link With Combat Roll", "CombatRoll", 0x2,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link With Super Jump", "SuperJump", 0x20,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Bat Glide", "BatGlide", 0x4,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Grapple", "Grapple", 0x8,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Use Hatch", "UseHatch", 0x10,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link HoverTube", "HoverTube", 0x40,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link BigJump", "BigJump", 0x1000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("NoDestinationCheck", "NoDestCheck", 0x200,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("JumpNow", "JumpNow", 0x400,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("DontJumpNow", "DontJumpNow", 0x800,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("For Goodies", "ForGoodies", 0x80,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("For Baddies", "ForBaddies", 0x100,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Requires Permission", "ReqPermission", 0x2000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Blockage", "Blockage", 0x4000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("TakeOver Jump Link", "TakeOver", 0x8000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Vehicle Only", "Vehicle", 0x10000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Party Only", "Party", 0x20000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Tightrope (Robin)", "TightropeRobin", 0x40000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("Tightrope (Batman)", "TightropeBatman", 0x80000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("Link with Climb", "Climb", 0x100000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link with Magnet", "MagnetClimb", 0x200000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("WallShuffle", "WallShuffle", 0x400000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("HazardProtection", "HazardProtection", 0x800000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("LedgeMove", "LedgeMove", 0x1000000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("DontToggle", "DontToggle", 0x2000000,
                           (void *)Batman_PathCnxCallback, 0);
  LEGO_AIPATHCNX_BLOCKAGE = 0x4000;
  LEGO_AIPATHCNX_WALLSHUFFLE = 0x400000;
  LEGO_AIPATHCNX_VARIANT_FLAG0 = 0x100000;
  LEGO_AIPATHCNX_VARIANT_FLAG1 = 0x200000;
  LEGO_AIPATHCNX_JUMP = 1;
  LEGO_AIPATHCNX_FORGOODIES = 0x80;
  LEGO_AIPATHCNX_FORBADDIES = 0x100;
  LEGO_AIPATHCNX_BIGJUMP = 0x1000;
  LEGO_AIPATHCNX_REQUIRESPERMISSION = 0x2000;
  LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x200;
  LEGO_AIPATHCNX_JUMP_NOW = 0x400;
  LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x800;
  LEGO_AIPATHCNX_UNK1000000 = 0x1000000;
  LEGO_AIPATHCNX_UNK8 = 8;
  LEGO_AIPATHCNX_UNK2000000 = 0x2000000;
  SetUnk00ad6954((i32)Batman_PreparingForSpecialMove);
  SetUnk00ad6958((i32)Batman_MidSpecialMove);
  g_unkac74ec = 0x402653;
}
