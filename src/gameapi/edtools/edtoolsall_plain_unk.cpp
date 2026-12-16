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

extern i8 edbits_what_game;

int NuStrCpy(char *dst, const char *src);

extern char edbits_level_filename[256];

struct SpecialBuf {
  i32 b[3];
};
char *NuSpecialGetName(SpecialBuf *sp);
int NuStrNICmp(const char *a, const char *b, int n);
i32 NuGScnNumSpecials(struct nugscn_s *scene);
void NuGScnGetSpecial(SpecialBuf *out, struct nugscn_s *scene, i32 idx);

// FUNCTION: LEGOBATMAN 0x005615d0
i32 edbitsFindSpecialByName(char *name, struct nugscn_s *scene) {
  if (scene != 0) {
    for (i32 i = 0; i < NuGScnNumSpecials(scene); i++) {
      SpecialBuf special;
      NuGScnGetSpecial(&special, scene, i);
      if (NuStrNICmp(NuSpecialGetName(&special), name, 0x13) == 0) {
        return i;
      }
    }
  }
  return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561640
void edbitsRegisterLevel(char *filename, i8 game) {
  if (filename) {
    NuStrCpy(edbits_level_filename, filename);
  } else {
    edbits_level_filename[0] = '\0';
  }
  edbits_what_game = game;
}

extern char edbits_level_save_extension[256];

extern char edbits_level_save_name[256];

extern char edbits_level_save_directory[256];

extern char edbits_general_save_extension[256];

extern char edbits_general_save_name[256];

extern char edbits_general_save_directory[256];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561680
void edbitsRegisterSaveFormat(char *general_save_directory,
                              char *general_save_name,
                              char *general_save_extension,
                              char *level_save_directory, char *level_save_name,
                              char *level_save_extension) {
  if (general_save_directory) {
    NuStrCpy(edbits_general_save_directory, general_save_directory);
  } else {
    edbits_general_save_directory[0] = '\0';
  }
  if (general_save_name) {
    NuStrCpy(edbits_general_save_name, general_save_name);
  } else {
    edbits_general_save_name[0] = '\0';
  }
  if (general_save_extension) {
    NuStrCpy(edbits_general_save_extension, general_save_extension);
  } else {
    edbits_general_save_extension[0] = '\0';
  }
  if (level_save_directory) {
    NuStrCpy(edbits_level_save_directory, level_save_directory);
  } else {
    edbits_level_save_directory[0] = '\0';
  }
  if (level_save_name) {
    NuStrCpy(edbits_level_save_name, level_save_name);
  } else {
    edbits_level_save_name[0] = '\0';
  }
  if (level_save_extension) {
    NuStrCpy(edbits_level_save_extension, level_save_extension);
  } else {
    edbits_level_save_extension[0] = '\0';
  }
}

extern char edbits_datapath[256];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561740
void edbitsRegisterDataPath(char *path) {
  if (path) {
    NuStrCpy(edbits_datapath, path);
  } else {
    edbits_datapath[0] = '\0';
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561780
PC_EDGRAINDIVIDUAL *GetIndGrassClump(i32 clump, i32 element) {
  return &IndGrassClumps[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                         element];
}

struct PC_EDGRACLUMP { // size 0x50
  u8 pad0[4];
  i32 element_count; // 0x04
  u8 pad8[0x50 - 8];
};

extern i32 EdgraMaxClumps;           // 0x00a2951c
extern i32 EdgraMaxIndividualClumps; // 0x00a29520
extern PC_EDGRACLUMP *GrassClumps;   // 0x00a29528
extern i32 *IndGrassClumpsUsed;      // 0x00a29530
extern i32 edgra_ind_clumps_used;    // 0x00a29534
extern i32 edgra_clumps_used;        // 0x00a2953c
extern i32 edgra_page_used[8];       // 0x009e8198
extern void *edgra_page_scene[8];    // 0x00a28a90
extern i32 edgra_page_on[8];         // 0x009e8984

void NuWindSetup(u8 **mem, i32 unused, i32 arg, i32 count);
void NuFadeObjSetup(VARIPTR *buffer, VARIPTR *buffer_end, i32 max_data,
                    i32 max_groups);

// FUNCTION: LEGOBATMAN 0x005617a0
void edgraSetup(VARIPTR *buffer, VARIPTR *end, i32 clumps,
                i32 individual_clumps, i32 units_per_clump) {
  EdgraMaxClumps = clumps;
  EdgraMaxIndividualClumps = individual_clumps;
  EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP = units_per_clump;
  if (units_per_clump == 0) {
    EdgraMaxIndividualClumps = 0;
  }
  buffer->addr = (buffer->addr + 15) & ~15u;
  GrassClumps = (PC_EDGRACLUMP *)buffer->void_ptr;
  buffer->addr += EdgraMaxClumps * sizeof(PC_EDGRACLUMP);
  IndGrassClumps = (PC_EDGRAINDIVIDUAL *)buffer->void_ptr;
  buffer->addr += EdgraMaxIndividualClumps *
                  EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP *
                  sizeof(PC_EDGRAINDIVIDUAL);
  IndGrassClumpsUsed = (i32 *)buffer->void_ptr;
  buffer->addr += EdgraMaxIndividualClumps * sizeof(i32);
  NuWindSetup((u8 **)buffer, (i32)end, 0x3000, clumps);
  NuFadeObjSetup(buffer, end, 0x3000, clumps);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00562100
void edgraClumpsReset(void) {
  i32 i;
  for (i = 0; i < EdgraMaxClumps; ++i) {
    GrassClumps[i].element_count = 0;
  }
  for (i = 0; i < 8; ++i) {
    edgra_page_used[i] = 0;
    edgra_page_scene[i] = 0;
    edgra_page_on[i] = 0;
  }
  edgra_clumps_used = 0;
  for (i = 0; i < EdgraMaxIndividualClumps; ++i) {
    IndGrassClumpsUsed[i] = 0;
  }
  edgra_ind_clumps_used = 0;
}

struct Unk00562be0Entry {
  i32 first;
  char pad[0x54];
};
extern Unk00562be0Entry g_unk009eaf08[512];
extern i32 edpp_page_used[8];
extern i32 g_unk00a0fa1c[8];
extern i32 g_unk009e8954[8];
extern i32 g_unk00a29550;
extern i32 g_unk009e89a8;

// FUNCTION: LEGOBATMAN 0x00562be0
void FUN_00562be0(void) {
  i32 i;
  for (i = 0; i < 512; ++i) {
    g_unk009eaf08[i].first = -1;
  }
  for (i = 0; i < 8; ++i) {
    edpp_page_used[i] = 0;
    g_unk00a0fa1c[i] = 0;
    g_unk009e8954[i] = 0;
  }
  g_unk00a29550 = 0;
  g_unk009e89a8 = 0;
}
