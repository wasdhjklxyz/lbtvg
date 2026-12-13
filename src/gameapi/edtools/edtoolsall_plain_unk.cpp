// gameapi/edtools/edtoolsall_plain.cpp (saga), between oggreader and
// terrain.c: the edbits registration setters.

#include "../../nu2api/nucore/common.h"

struct nugscn_s;

// GLOBAL: LEGOBATMAN 0x00a28d00
void *unk_00a28d00;
// GLOBAL: LEGOBATMAN 0x00a28d04
struct nugscn_s *edbits_things_scene;
// GLOBAL: LEGOBATMAN 0x00a28d08
void *unk_00a28d08;

// FUNCTION: LEGOBATMAN 0x00561560
extern "C" void SetUnk00a28d00(void *value) { unk_00a28d00 = value; }

// FUNCTION: LEGOBATMAN 0x00561570
extern "C" void edbitsRegisterThingsScene(struct nugscn_s *scene) {
  edbits_things_scene = scene;
}

// FUNCTION: LEGOBATMAN 0x00561580
extern "C" void SetUnk00a28d08(void *value) { unk_00a28d08 = value; }

#include "../../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct PC_EDGRAINDIVIDUAL { // size 0x20
  NUVEC position;                   // 0x00
  f32 scale;                        // 0x0c
  i16 rotation_z;                   // 0x10
  i16 rotation_y;                   // 0x12
  u8 unknown_14[0xc];               // 0x14
} PC_EDGRAINDIVIDUAL;

extern i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;

extern PC_EDGRAINDIVIDUAL *IndGrassClumps;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561780
PC_EDGRAINDIVIDUAL *GetIndGrassClump(i32 clump, i32 element) {
  return &IndGrassClumps[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                         element];
}
