// gameapi/saveload_unk.cpp: placed by tools/new.py. The leaked __FILE__ says
// gameapi/gui/gamemenu/apisave.c (C linkage below to match).

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"
#include <stddef.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// GLOBAL: LEGOBATMAN 0x0099efd0
extern i32 SAVESLOTS;
typedef void (*SAVE_VOID_FN)(void);
// GLOBAL: LEGOBATMAN 0x0099efd4
extern f32 memcard_autosavecanceldelay;
// GLOBAL: LEGOBATMAN 0x00ad73d0
extern f32 memcard_loadmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e4
extern f32 memcard_loadresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73d4
extern f32 memcard_savemessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e8
extern f32 memcard_saveresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad7398
extern f32 memcard_autosavepredelay;
// GLOBAL: LEGOBATMAN 0x00ad739c
extern f32 memcard_autosavepostdelay;
// GLOBAL: LEGOBATMAN 0x00ad73a0
extern i32 memcard_autosaveinprogress;
// GLOBAL: LEGOBATMAN 0x00ad73d8
extern f32 memcard_formatmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73ec
extern f32 memcard_formatresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73dc
extern f32 memcard_createmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f0
extern f32 memcard_createresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e0
extern f32 memcard_deletemessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f4
extern f32 memcard_deleteresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f8
extern f32 memcard_message_delay;
// GLOBAL: LEGOBATMAN 0x00ad73fc
extern f32 memcard_result_delay;
// GLOBAL: LEGOBATMAN 0x00969010
extern i32 saveload_cardtype;
// GLOBAL: LEGOBATMAN 0x00ad73c0
extern i32 memcard_justformatted;
// GLOBAL: LEGOBATMAN 0x00ad3434
extern i32 saveload_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x00ad7394
extern i32 memcard_autosavestarted;
// GLOBAL: LEGOBATMAN 0x00ad738c
extern i32 memcard_savefailed;
// GLOBAL: LEGOBATMAN 0x00ad7390
extern i32 memcard_autosaveneeded;
// GLOBAL: LEGOBATMAN 0x00ad73a4
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x00ad7374
extern i32 memcard_loadneeded;
// GLOBAL: LEGOBATMAN 0x00ad341c
extern i32 saveload_status;
// GLOBAL: LEGOBATMAN 0x00969018
extern i32 saveload_cardformatted;
// GLOBAL: LEGOBATMAN 0x00ad7368
extern i32 memcard_slot;
// GLOBAL: LEGOBATMAN 0x00ad7380
extern i32 memcard_loadcorrupt;
// GLOBAL: LEGOBATMAN 0x00ad7378
extern i32 memcard_loadstarted;
// GLOBAL: LEGOBATMAN 0x00ad737c
extern i32 memcard_loadfailed;
// GLOBAL: LEGOBATMAN 0x00ad3420
extern i32 saveload_error;
// GLOBAL: LEGOBATMAN 0x0096901c
extern i32 saveload_autosave;
// GLOBAL: LEGOBATMAN 0x00ad72cc
extern i32 MenuLoadOccurred;
// GLOBAL: LEGOBATMAN 0x00ad7384
extern i32 memcard_saveneeded;
// GLOBAL: LEGOBATMAN 0x00ad7388
extern i32 memcard_savestarted;
// GLOBAL: LEGOBATMAN 0x00ad73a8
extern i32 memcard_deleteneeded;
// GLOBAL: LEGOBATMAN 0x00ad73ac
extern i32 memcard_deletestarted;
// GLOBAL: LEGOBATMAN 0x00ad73b0
extern i32 memcard_deletefailed;
// GLOBAL: LEGOBATMAN 0x00ad73b4
extern i32 memcard_formatme;
// GLOBAL: LEGOBATMAN 0x00ad73b8
extern i32 memcard_formatting;
// GLOBAL: LEGOBATMAN 0x00ad73bc
extern i32 memcard_formatfailed;
// GLOBAL: LEGOBATMAN 0x00ad72d4
extern i32 MenuSaveOccurred;
// GLOBAL: LEGOBATMAN 0x00ad7430
extern SAVE_VOID_FN savesuccessfn;

// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00ad7355
extern u8 MENUFLASH0R;
// GLOBAL: LEGOBATMAN 0x0099e3d7
extern u8 MENUFLASH0G;
// GLOBAL: LEGOBATMAN 0x0099e3d8
extern u8 MENUFLASH0B;
// GLOBAL: LEGOBATMAN 0x0099e3d9
extern u8 MENUFLASH1R;
// GLOBAL: LEGOBATMAN 0x00ad7356
extern u8 MENUFLASH1G;
// GLOBAL: LEGOBATMAN 0x0099e3da
extern u8 MENUFLASH1B;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 menu_pulsate;
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 MENUENTRYR;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 MENUENTRYG;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 MENUENTRYB;
// GLOBAL: LEGOBATMAN 0x0099e474
extern char *apitxt_NEWSAVE;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;
// GLOBAL: LEGOBATMAN 0x0099e3c4
extern f32 MenuTextScale;
// GLOBAL: LEGOBATMAN 0x00ad742c
extern i32 memcard_slotsused;
// GLOBAL: LEGOBATMAN 0x00ad7350
extern u8 MENUNORMALB;
// GLOBAL: LEGOBATMAN 0x0099e3d0
extern u8 MENUNORMALR;
// GLOBAL: LEGOBATMAN 0x0099e3d1
extern u8 MENUNORMALG;
// GLOBAL: LEGOBATMAN 0x0099e418
extern char *apitxt_SLOT;
// GLOBAL: LEGOBATMAN 0x0099e41c
extern char *apitxt_PRESENT;
// GLOBAL: LEGOBATMAN 0x00969014
extern i32 saveload_freespace;
// GLOBAL: LEGOBATMAN 0x0099efdc
extern i32 SAVESIZE_ADDITIONAL;
// GLOBAL: LEGOBATMAN 0x0099e420
extern char *apitxt_EMPTY;
// GLOBAL: LEGOBATMAN 0x0099e424
extern char *apitxt_NOSPACE;
// GLOBAL: LEGOBATMAN 0x00ad7354
extern u8 MENUWARNB;
// GLOBAL: LEGOBATMAN 0x00ad7353
extern u8 MENUWARNG;
// GLOBAL: LEGOBATMAN 0x0099e3d6
extern u8 MENUWARNR;
// GLOBAL: LEGOBATMAN 0x0099e3a8
extern void (*drawslotinfofn)(f32, f32, i32, i32);

typedef i32 (*SAVE_HASH_FN)(void);
// GLOBAL: LEGOBATMAN 0x00ad7418
extern SAVE_HASH_FN memcard_hashfn;
// GLOBAL: LEGOBATMAN 0x00ad7408
extern void *memcard_savedata;
// GLOBAL: LEGOBATMAN 0x00ad7410
extern i32 memcard_savedatasize;
// GLOBAL: LEGOBATMAN 0x00ad740c
extern void *memcard_savedatabuffer;
// GLOBAL: LEGOBATMAN 0x00ad7414
extern i32 g_saveUnk00ad7414;
// GLOBAL: LEGOBATMAN 0x00ad741c
extern i32 g_saveUnk00ad741c;

// Batman's version: no header data, at most 6 slots.
// FUNCTION: LEGOBATMAN 0x006c1590
extern "C" void SaveSystemInitialiseEx(i32 slots, SAVE_HASH_FN make_save_hash,
                                       void *save, i32 save_size, i32 arg5,
                                       i32 arg6) {
  SAVESLOTS = slots;
  if (slots >= 6)
    SAVESLOTS = 6;
  memcard_hashfn = make_save_hash;
  memcard_savedata = save;
  memcard_savedatasize = save_size;
  memcard_savedatabuffer = NuMemAllocFn(save_size + 4, __FILE__, 0x6d);
  g_saveUnk00ad7414 = arg5;
  g_saveUnk00ad741c = arg6;
}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale,
              f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha,
              i32 limit, u8 a14);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c16b0
i32 ChecksumSaveData(void *buffer, i32 size) {
  u32 sum;
  i32 i;
  sum = 0x5c0999;
  for (i = 0; i < size / 4; i++) {
    sum += ((u32 *)buffer)[i];
  }
  return (i32)sum;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

extern struct vufnt_s *QFont3D;

extern struct vufnt_s *QFont2DZ;

void NuQFntDestroy(VUFNT *);

extern struct vufnt_s *QFont2DLower;

i32 memcard_autosave = 0;

i32 memcard_autosaveenabled = 0;

extern i32 memcard_autosave_blocked;

f32 NuTimeGetFrameTime(void);

void saveloadASLoad(i32 slot, void *buffer, i32 size);

void NuMemCpy(void *destination, const void *source, u32 count);

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash);

void SaveGame_SetSlotName(i32 slot);

void Unk_0067b6c0(void);

// from saga gameapi/gamemenuall.cpp
// STUB: LEGOBATMAN 0x006c16e0
void UpdateSaveSlots(void) {
  const f32 elapsed = NuTimeGetFrameTime();
  if (memcard_autosavecanceldelay > 0.0f) {
    memcard_autosavecanceldelay -= elapsed;
  }
  if (memcard_loadmessage_delay > 0.0f) {
    memcard_loadmessage_delay -= elapsed;
  } else if (memcard_loadresult_delay > 0.0f) {
    memcard_loadresult_delay -= elapsed;
  }
  if (memcard_savemessage_delay > 0.0f) {
    memcard_savemessage_delay -= elapsed;
  } else if (memcard_saveresult_delay > 0.0f) {
    memcard_saveresult_delay -= elapsed;
  }
  if (memcard_autosavepredelay > 0.0f) {
    memcard_autosavepredelay -= elapsed;
  } else if (memcard_autosavepostdelay > 0.0f) {
    memcard_autosavepostdelay -= elapsed;
    if (memcard_autosavepostdelay <= 0.0f) {
      memcard_autosaveinprogress = 0;
    }
  }
  if (memcard_formatmessage_delay > 0.0f) {
    memcard_formatmessage_delay -= elapsed;
  } else if (memcard_formatresult_delay > 0.0f) {
    memcard_formatresult_delay -= elapsed;
  }
  if (memcard_createmessage_delay > 0.0f) {
    memcard_createmessage_delay -= elapsed;
  } else if (memcard_createresult_delay > 0.0f) {
    memcard_createresult_delay -= elapsed;
  }
  if (memcard_deletemessage_delay > 0.0f) {
    memcard_deletemessage_delay -= elapsed;
  } else if (memcard_deleteresult_delay > 0.0f) {
    memcard_deleteresult_delay -= elapsed;
  }
  if (memcard_message_delay > 0.0f) {
    memcard_message_delay -= elapsed;
  } else if (memcard_result_delay > 0.0f) {
    memcard_result_delay -= elapsed;
  }

  if (saveload_cardtype != 2) {
    memcard_justformatted = 0;
  }
  if (saveload_autosavedisabled != 0) {
    if (memcard_autosavestarted != 0) {
      memcard_savefailed = 1;
      memcard_saveresult_delay = 1.5f;
    }
    memcard_autosavestarted = 0;
    memcard_autosavepredelay = 0.0f;
    memcard_autosaveinprogress = 0;
    memcard_autosaveneeded = 0;
    memcard_autosavepostdelay = 0.0f;
    memcard_autosavedisabled = 1;
    saveload_autosavedisabled = 0;
  }

  if (memcard_loadneeded != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2 &&
        saveload_cardformatted != 0) {
      memcard_loadmessage_delay = 1.5f;
      if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
        memcard_loadneeded = 0;
        memcard_loadstarted = 0;
        memcard_loadfailed = 1;
        return;
      }
      saveloadASLoad(memcard_slot, memcard_savedatabuffer,
                     memcard_savedatasize + 4);
      memcard_loadneeded = 0;
      memcard_loadcorrupt = 0;
      if (saveload_status != 1) {
        memcard_loadstarted = 1;
        memcard_loadfailed = 0;
      } else {
        memcard_loadstarted = 0;
        memcard_loadfailed = 1;
      }
    }
  } else if (memcard_loadstarted != 0 && saveload_status == 1) {
    memcard_loadstarted = 0;
    if (saveload_error == 0) {
      if (ChecksumSaveData(memcard_savedatabuffer, memcard_savedatasize) !=
          *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize)) {
        memcard_loadcorrupt = 1;
        saveload_autosave = -1;
      } else {
        NuMemCpy(memcard_savedata, memcard_savedatabuffer,
                 memcard_savedatasize);
        MenuLoadOccurred = 1;
      }
    } else {
      memcard_loadfailed = 1;
      saveload_autosave = -1;
    }
  }

  if (memcard_autosaveneeded != 0) {
    memcard_autosaveneeded = 0;
    if (saveload_autosave != -1) {
      memcard_autosavepredelay = 1.0f;
      memcard_autosavestarted = 1;
      memcard_autosaveinprogress = 1;
    }
  } else if (memcard_autosavestarted != 0 && memcard_saveneeded == 0 &&
             memcard_savestarted == 0 && memcard_autosavepredelay <= 0.0f) {
    memcard_slot = saveload_autosave;
    memcard_saveneeded = 1;
  }

  if (memcard_saveneeded != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2 &&
        saveload_cardformatted != 0) {
      i32 save_hash;
      memcard_savemessage_delay = 1.5f;
      if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
        memcard_saveneeded = 0;
        memcard_savestarted = 0;
        memcard_savefailed = 1;
        return;
      }
      save_hash = memcard_hashfn != NULL ? memcard_hashfn() : -1;
      if (memcard_slot != -1) {
        NuMemCpy(memcard_savedatabuffer, memcard_savedata,
                 memcard_savedatasize);
        *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize) =
            ChecksumSaveData(memcard_savedatabuffer, memcard_savedatasize);
        saveloadASSave(memcard_slot, memcard_savedatabuffer,
                       memcard_savedatasize + 4, (u32)save_hash);
      }
      memcard_saveneeded = 0;
      memcard_savestarted = 1;
      memcard_savefailed = 0;
      memcard_justformatted = 0;
    }
  } else if (memcard_savestarted != 0 && saveload_status == 1) {
    memcard_savestarted = 0;
    if (saveload_error != 0) {
      memcard_savefailed = 1;
      if (saveload_autosave != -1) {
        saveload_autosavedisabled = 1;
        memcard_saveresult_delay = 1.5f;
        saveload_autosave = -1;
        memcard_autosavedisabled = 1;
      }
      memcard_autosaveinprogress = 0;
      memcard_autosavestarted = 0;
    } else {
      MenuSaveOccurred = 1;
      if (savesuccessfn != NULL) {
        savesuccessfn();
      }
      if (memcard_autosavestarted != 0) {
        memcard_autosavepostdelay = 1.0f;
        memcard_autosavestarted = 0;
      }
    }
  }

  if (memcard_deleteneeded != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2 &&
        saveload_cardformatted != 0) {
      SaveGame_SetSlotName(memcard_slot);
      memcard_deleteneeded = 0;
      memcard_deletemessage_delay = 1.5f;
      memcard_deletestarted = 1;
      memcard_deletefailed = 0;
    }
  } else if (memcard_deletestarted != 0 && saveload_status == 1) {
    memcard_deletestarted = 0;
    memcard_deletefailed = 0;
    if (saveload_error != 0) {
      memcard_deletefailed = 1;
    }
  }
  if (memcard_formatme != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2) {
      Unk_0067b6c0();
      memcard_formatme = 0;
      memcard_formatmessage_delay = 1.5f;
      memcard_formatting = 1;
      memcard_formatfailed = 0;
      memcard_justformatted = 0;
    }
  } else if (memcard_formatting != 0 && saveload_status == 3) {
    memcard_formatting = 0;
    if (saveload_error == 0) {
      memcard_justformatted = 1;
    } else {
      memcard_formatfailed = 1;
    }
  }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c1d40
i32 TriggerAutoSave(void) {
  if (memcard_autosave_blocked == 0 && memcard_autosave != 0 &&
      memcard_autosaveenabled != 0 && saveload_autosave != -1) {
    memcard_autosaveneeded = 1;
    MenuSaveOccurred = 0;
    return 1;
  }
  return 0;
}

extern void (*buttonmapfn)(char *, char *);
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrCpy(char *dst, const char *src);
int PcInput_GetCtrlStringPlayer();
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out);

extern i32 g_unk00ad746c;

typedef struct vufnt_s VUFNT;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// FUNCTION: LEGOBATMAN 0x006c1d90
void MatrixTextStringEncodeSpace_006c1d90(unsigned char *source,
                                          u16 *destination, void *font) {
  u16 *dst2 = destination;
  u16 character;
  if (*source != '\0') {
    do {
      source = NuUnicodeCharFromUTF8(&character, source);
      if (character == 0xac) {
        character = ' ';
      } else if (character == '~') {
        if (*source == '\0') {
          break;
        }
        source = NuUnicodeCharFromUTF8(&character, source);
        continue;
      }
      *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
      if (*destination == 0xffff) {
        NuUnicodeCharFromUTF8(&character,
                              (unsigned char *)((char *)("\xe2\x96\xa1")));
        *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
        if (*destination == 0xffff) {
          *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
        }
      }
      ++destination;
    } while (*source != '\0');
    *destination = 0;
    return;
  }
  *destination = 0;
}

// FUNCTION: LEGOBATMAN 0x006c1e50
extern i32 g_unk00ad7448;
extern void *g_unk00ad7434;
void Text3DStringEncode(char *source, u16 *destination) {
  void *font = (void *)g_unk00ad7448;
  if (font == 0) {
    font = g_unk00ad7434;
  }
  MatrixTextStringEncodeSpace_006c1d90((u8 *)source, destination, font);
}

// FUNCTION: LEGOBATMAN 0x006c1e80
void SetUnk00ad746c(i32 v) {
  if (v) {
    g_unk00ad746c = v;
  }
}

// FUNCTION: LEGOBATMAN 0x006c1ee0
// from saga-pc gameapi/gamemenuall.cpp
void TextDecodeCodeword(char *source, char *destination) {
  i32 button;
  i32 device;
  if (buttonmapfn != NULL) {
    buttonmapfn(source, source);
  }
  if (NuStrICmp(source, "back") == 0) {
    NuStrCpy(source, "circle");
  }
  if (NuStrICmp(source, "accept") == 0) {
    NuStrCpy(source, "cross");
  }
  if (NuStrICmp(source, "back") == 0) {
    NuStrCpy(source, "triangle");
  }
  if (NuStrICmp(source, "wii") == 0) {
    NuStrCpy(source, "logo");
  }
  if (NuStrICmp(source, "playstation") == 0) {
    NuStrCpy(source, "logo");
  }
  NuStrCpy(destination, source);
  button = -1;
  if (NuStrICmp(source, "padup") == 0) {
    button = 8;
  } else if (NuStrICmp(source, "padright") == 0) {
    button = 9;
  } else if (NuStrICmp(source, "paddown") == 0) {
    button = 10;
  } else if (NuStrICmp(source, "padleft") == 0) {
    button = 11;
  } else if (NuStrICmp(source, "triangle") == 0) {
    button = 12;
  } else if (NuStrICmp(source, "circle") == 0) {
    button = 13;
  } else if (NuStrICmp(source, "cross") == 0) {
    button = 14;
  } else if (NuStrICmp(source, "square") == 0) {
    button = 15;
  } else if (NuStrICmp(source, "l1") == 0) {
    button = 16;
  } else if (NuStrICmp(source, "l2") == 0) {
    button = 17;
  } else if (NuStrICmp(source, "r1") == 0) {
    button = 18;
  } else if (NuStrICmp(source, "r2") == 0) {
    button = 19;
  } else if (NuStrICmp(source, "l3") == 0) {
    button = 20;
  } else if (NuStrICmp(source, "r3") == 0) {
    button = 21;
  } else if (NuStrICmp(source, "select") == 0) {
    button = 22;
  } else if (NuStrICmp(source, "start") == 0) {
    button = 23;
  }
  device = PcInput_GetCtrlStringPlayer();
  if (device < 0) {
    device = 0;
  }
  PcInput_GetCtrlInputString(device, button, destination);
}

extern i32 g_unk00ad7470;

extern i32 g_unk00ad7448;
extern void *g_unk00ad7434;
extern void *g_unk00ad744c;
extern f32 g_unk0099f02c;
extern f32 g_unk0099eff0;
extern f32 g_unk0099efec;
struct Fnt006c2370 {
  char pad0[0x14];
  f32 f14;
};
void NuQFntSet(VUFNT *font);
void NuQFntSetScale(VUFNT *font, f32 x, f32 y);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
void FUN_006c1d90(void *text, u16 *dst, void *font);
f32 FUN_007105a0(void *font, u16 *text);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c2150
void TextDecode(char *text, u8 *destination) {
  u8 *source = (u8 *)text;
  i32 input = 0;
  i32 output = 0;
  char codeword[512];
  char decoded[512];
  if (source[0] != 0) {
    do {
      if (source[input] == '[' && source[input + 1] == '[') {
        i32 length = 0;
        i32 index;
        input += 2;
        while (source[input] != 0 && source[input] != ']') {
          codeword[length++] = source[input++];
        }
        while (source[input] == ']') {
          ++input;
        }
        codeword[length] = 0;
        TextDecodeCodeword(codeword, decoded);
        for (index = 0; decoded[index] != 0; ++index) {
          destination[output++] = decoded[index];
        }
      } else if (source[input] == 0xe3 && source[input + 1] == 0x80 &&
                 source[input + 2] == 0x80) {
        destination[output++] = ' ';
        input += 3;
      } else if (source[input] == 0xe3 && source[input + 1] == 0x80 &&
                 source[input + 2] == 0x81) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else if (source[input] == 0xe3 && source[input + 1] == 0x80 &&
                 source[input + 2] == 0x82) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else if (source[input] == 0xef && source[input + 1] == 0xbc &&
                 source[input + 2] == 0x81) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else if (source[input] == 0xef && source[input + 1] == 0xbc &&
                 source[input + 2] == 0x9f) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else {
        destination[output++] = source[input++];
        while (source[input] >= 0x80 && source[input] <= 0xbf) {
          destination[output++] = source[input++];
        }
      }
    } while (output < 480 && source[input] != 0);
  }
  destination[output] = 0;
}

// FUNCTION: LEGOBATMAN 0x006c2370
f32 FUN_006c2370(void *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, u32 colour,
                 i32 flag) {
  void *base = g_unk00ad7448 ? (void *)g_unk00ad7448 : g_unk00ad7434;
  void *font;
  f32 relative_scale;
  u16 encoded[512];
  f32 width;
  if (flag != 0 && g_unk00ad744c != NULL) {
    relative_scale = ((Fnt006c2370 *)base)->f14 /
                     ((Fnt006c2370 *)g_unk00ad744c)->f14 * g_unk0099f02c;
    font = g_unk00ad744c;
  } else {
    font = g_unk00ad7448 ? (void *)g_unk00ad7448 : g_unk00ad7434;
    relative_scale = 1.0f;
  }
  NuQFntSet((VUFNT *)font);
  NuQFntSetScale((VUFNT *)font, sx * g_unk0099efec * relative_scale,
                 sy * g_unk0099eff0 * relative_scale);
  FUN_006c1d90(text, encoded, font);
  width = FUN_007105a0(font, encoded);
  NuQFntSetColour((VUFNT *)font, colour);
  NuQFntMove((VUFNT *)font, x, y, z);
  NuQFntPrintW((VUFNT *)font, encoded);
  return width;
}

// FUNCTION: LEGOBATMAN 0x006c24a0
void SetUnk00ad7470(i32 v) { g_unk00ad7470 = v; }

extern i32 g_unk00ad7448;

extern VUFNT *SmartTextFont;
// GLOBAL: LEGOBATMAN 0x0099efe4
extern f32 TextScaleX;
// GLOBAL: LEGOBATMAN 0x0099efe8
extern f32 TextScaleY;
enum { TEXT_ALIGN_TOP = 1, TEXT_ALIGN_BOTTOM = 4 };
// GLOBAL: LEGOBATMAN 0x00ad7290
extern f32 text3d_width;
// GLOBAL: LEGOBATMAN 0x00ad69c8
extern f32 text3d_height;
// GLOBAL: LEGOBATMAN 0x00ad7468
extern i32 TextPrintMode;
// GLOBAL: LEGOBATMAN 0x00ad7464
extern i32 followon_line;
// GLOBAL: LEGOBATMAN 0x0099f024
extern i32 Unk0099f024;
// GLOBAL: LEGOBATMAN 0x0099f020
extern u32 Unk0099f020;
// GLOBAL: LEGOBATMAN 0x0099f070
extern i32 Unk0099f070;
// GLOBAL: LEGOBATMAN 0x0099f074
extern i32 Unk0099f074;
// GLOBAL: LEGOBATMAN 0x0099f078
extern i32 Unk0099f078;
// GLOBAL: LEGOBATMAN 0x0099effc
extern u8 text_preset_r[12];
// GLOBAL: LEGOBATMAN 0x0099f008
extern u8 text_preset_g[12];
// GLOBAL: LEGOBATMAN 0x0099f014
extern u8 text_preset_b[12];
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
f32 NuQFntHeight(VUFNT *font);
f32 NuQFntBaseline(VUFNT *font);

#define IS_BUTTON(d, i)                                                        \
  (((d)[i] == 0xd4 && (d)[(i) + 1] >= 0xb1 && (d)[(i) + 1] <= 0xbf) ||         \
   ((d)[i] == 0xd5 && (d)[(i) + 1] == 0x80))

// FUNCTION: LEGOBATMAN 0x006c24b0
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale,
              f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha,
              i32 limit, u8 a14) {
  u8 alpha_byte = alpha;
  i32 chars;
  f32 width;
  f32 height;
  f32 baseline_y;
  f32 button_scale;
  f32 button_width;
  f32 normal_width;
  f32 ratio;
  f32 scaled_width;
  f64 half_height;
  u8 decoded[512];
  u8 normal[512];
  u8 buttons[512];
  u8 fragment[512];
  u16 encoded[512];
  u16 button_encoded[512];
  u16 normal_encoded[512];
  i32 button_count;
  i32 normal_count;
  i32 count;
  i32 button_font;
  i32 preset;
  i32 i;
  u32 colour;

  if (limit == 0) {
    return;
  }
  text3d_width = 0.0f;
  text3d_height = 0.0f;
  if ((SmartTextFont != NULL ? SmartTextFont : QFont2D) == NULL ||
      text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
    return;
  }
  x_scale = TextScaleX * x_scale;
  y_scale = TextScaleY * y_scale;
  if (x < -2.0f || x > 2.0f || y < -2.0f || y > 2.0f) {
    return;
  }
  if (TextPrintMode != 0) {
    NuQFntPushPrintMode(3);
  } else {
    NuQFntPushPrintMode(2);
  }

  TextDecode(text, decoded);
  if (followon_line == 0) {
    NuQFntSet((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  }

  Text3DStringEncode((char *)decoded, encoded);
  NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                 g_unk0099efec * x_scale, g_unk0099eff0 * y_scale);
  text3d_width =
      FUN_007105a0((SmartTextFont != NULL ? SmartTextFont : QFont2D), encoded);
  width = text3d_width;
  text3d_height =
      NuQFntHeight((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  height = text3d_height;
  baseline_y =
      NuQFntBaseline((SmartTextFont != NULL ? SmartTextFont : QFont2D)) + y;
  half_height = (f64)height * 0.5;
  y = baseline_y - half_height;
  if (Unk0099f070 != -1) {
    red = Unk0099f070;
  }
  if (Unk0099f074 != -1) {
    green = Unk0099f074;
  }
  if (Unk0099f078 != -1) {
    blue = Unk0099f078;
  }
  if (x_scale != y_scale) {
    i = 0;
    button_width = 0.0f;
    normal_width = 0.0f;
    button_count = 0;
    normal_count = 0;
    switch (g_unk00ad7470) {
    case 1:
      button_scale = x_scale;
      break;
    case 2:
      button_scale = y_scale;
      break;
    default:
      button_scale = (y_scale + x_scale) * 0.5;
      break;
    }

    for (; decoded[i] != 0;) {
      if (IS_BUTTON(decoded, i)) {
        buttons[button_count++] = decoded[i++];
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          buttons[button_count++] = decoded[i++];
        }
      } else {
        normal[normal_count++] = decoded[i++];
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          normal[normal_count++] = decoded[i++];
        }
      }
    }
    buttons[button_count] = 0;
    normal[normal_count] = 0;

    if (button_count != 0) {
      Text3DStringEncode((char *)buttons, button_encoded);
      NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                     g_unk0099efec * button_scale,
                     g_unk0099eff0 * button_scale);
      button_width = FUN_007105a0(
          (SmartTextFont != NULL ? SmartTextFont : QFont2D), button_encoded);
    }
    if (normal_count != 0) {
      Text3DStringEncode((char *)normal, normal_encoded);
      NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                     g_unk0099efec * x_scale, g_unk0099eff0 * y_scale);
      normal_width = FUN_007105a0(
          (SmartTextFont != NULL ? SmartTextFont : QFont2D), normal_encoded);
    }
    if (normal_width != 0.0f) {
      ratio = (width - button_width) / normal_width;
      x_scale = ratio * x_scale;
    } else {
      switch (g_unk00ad7470) {
      case 2:
        button_scale = y_scale;
        scaled_width = y_scale * width;
        width = scaled_width / x_scale;
        break;
      default:
        button_scale = x_scale;
        break;
      }
    }
  } else {
    button_scale = x_scale;
  }
  if ((alignment & TEXT_ALIGN_BOTTOM) != 0) {
    y = (f32)((f64)y - g_unk0099f02c * half_height);
  } else if ((alignment & TEXT_ALIGN_TOP) != 0) {
    y = (f32)((f64)y + g_unk0099f02c * half_height);
  }
  if ((alignment & 2) == 0) {
    if ((alignment & 8) != 0) {
      x -= width;
    } else {
      x -= width * 0.5;
    }
  }
  count = 0;
  i = 0;
  button_font = 0;
  if (followon_line == 0) {
    if (Unk0099f024 != 0) {
      Unk0099f020 = ((u32)alpha_byte << 24) | ((u32)(blue >> 1) << 16) |
                    ((u32)(green >> 1) << 8) | (red >> 1);
    } else {
      Unk0099f020 =
          ((u32)alpha_byte << 24) | ((u32)blue << 16) | ((u32)green << 8) | red;
    }
  }

  chars = 0;
  if (decoded[0] != 0) {
    do {
      if (limit != -1 && chars >= limit) {
        break;
      }
      if (decoded[i] == '~') {
        ++i;
        if (decoded[i] == '~') {
          if (Unk0099f024 != 0) {
            colour = ((u32)alpha_byte << 24) | ((u32)(blue >> 1) << 16) |
                     ((u32)(green >> 1) << 8) | (red >> 1);
          } else {
            colour = ((u32)alpha_byte << 24) | ((u32)blue << 16) |
                     ((u32)green << 8) | red;
          }
        } else {
          preset = decoded[i] - '0';
          if (red == 0 && green == 0 && blue == 0) {
            colour = (u32)alpha_byte << 24;
          } else if (Unk0099f024 != 0) {
            colour = ((u32)alpha_byte << 24) |
                     ((u32)text_preset_b[preset] << 16) |
                     ((u32)text_preset_g[preset] << 8) | text_preset_r[preset];
          } else {
            colour = ((2 * text_preset_r[preset]) & 255) |
                     (((2 * text_preset_b[preset]) & 255) << 16) |
                     (((2 * text_preset_g[preset]) & 255) << 8) |
                     ((u32)alpha_byte << 24);
          }
        }
        ++i;
        if (count > 0 && colour != Unk0099f020) {
          fragment[count] = 0;
          if (button_font != 0) {
            x += FUN_006c2370(fragment, x, y, z, button_scale, button_scale,
                              Unk0099f020, button_font);
          } else {
            x += FUN_006c2370(fragment, x, y, z, x_scale, y_scale, Unk0099f020,
                              button_font);
          }
          count = 0;
        }
        Unk0099f020 = colour;
      } else if (IS_BUTTON(decoded, i)) {
        if (count > 0 && button_font == 0) {
          fragment[count] = 0;
          x += FUN_006c2370(fragment, x, y, z, x_scale, y_scale, Unk0099f020,
                            button_font);
          count = 0;
        }
        button_font = 1;
        fragment[count++] = decoded[i++];
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          fragment[count++] = decoded[i++];
        }
      } else {
        if (count > 0 && button_font != 0) {
          fragment[count] = 0;
          x += FUN_006c2370(fragment, x, y, z, button_scale, button_scale,
                            Unk0099f020, button_font);
          count = 0;
        }
        fragment[count++] = decoded[i++];
        button_font = 0;
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          fragment[count++] = decoded[i++];
        }
      }
      if (count > 508) {
        break;
      }
      ++chars;
    } while (decoded[i] != 0);
    if (count > 0) {
      if (limit != -1 && a14 != 0 && chars == limit) {
        fragment[count++] = a14;
      }
      fragment[count] = 0;
      if (button_font != 0) {
        FUN_006c2370(fragment, x, y, z, button_scale, button_scale, Unk0099f020,
                     button_font);
      } else {
        FUN_006c2370(fragment, x, y, z, x_scale, y_scale, Unk0099f020,
                     button_font);
      }
    }
  }
  NuQFntPopPrintMode();
}

#undef IS_BUTTON

// FUNCTION: LEGOBATMAN 0x006c2fd0
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
  Text3DEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha, -1,
           0);
}

// FUNCTION: LEGOBATMAN 0x006c3030
void Text3DEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
               u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
  if (QFont2DLower != NULL) {
    VUFNT *saved_font = SmartTextFont;
    SmartTextFont = QFont2DLower;
    FUN_006c2fd0(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha);
    SmartTextFont = saved_font;
  }
}

struct MSGMTL_s {
  u8 pad0[0x40];
  u32 b0 : 4;
  u32 b4 : 2;
  u32 b6 : 2;
  u32 b8 : 2;
  u32 b10 : 2;
  u32 b12 : 2;
  u32 b14 : 2;
  u32 b16 : 2;
  u32 b18 : 1;
};
MSGMTL_s *NuMtlCreate(i32 count);
void NuMtlUpdate(struct numtl_s *mtl);
extern MSGMTL_s *MessageMtl;
extern i32 MessageMtlInit;

i32 NuLanguageGet(void);
#define NULANGUAGE_JAPANESE 0

i32 NuStrLen(const char *text);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c30b0
i32 FindNextBreak(u8 *text, i32 index) {
  i32 japanese = 0;
  i32 ascii_start;
  i32 length;
  i32 count;
  if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
    japanese = 1;
  }
  count = 0;
  length = NuStrLen((char *)text);
  while (text[index] >= 0x80 && text[index] <= 0xbf) {
    --index;
  }
  if (((text[index] == ' ' && text[index + 1] != '!' &&
        text[index + 1] != '?' && text[index + 1] != ';' &&
        text[index + 1] != ':') ||
       (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' ||
       text[index] == ',')) {
    return index;
  }
  ascii_start = text[index] <= 0x7f;
  for (;;) {
    ++count;
    if ((japanese && count > 10 && !ascii_start) || count > 20) {
      break;
    }
    if (++index >= length) {
      return length;
    }
    while (text[index] >= 0x80 && text[index] <= 0xbf) {
      ++index;
    }
    if (((text[index] == ' ' && text[index + 1] != '!' &&
          text[index + 1] != '?' && text[index + 1] != ';' &&
          text[index + 1] != ':') ||
         (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' ||
         text[index] == ',' || text[index] == '_')) {
      return index;
    }
    if (japanese && ((text[index] <= 0x7f && !ascii_start) ||
                     (text[index] >= 0x80 && ascii_start))) {
      break;
    }
  }
  if (text[index] == '~') {
    if (index > 0 && text[index - 1] == '~') {
      --index;
    }
  } else if (index > 0 && text[index - 1] == '~' && index > 1 &&
             text[index - 2] != '~') {
    --index;
  }
  return index;
}

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c3240
i32 FindNearestBreak(u8 *text, i32 index) {
  i32 japanese = 0;
  i32 ascii_start;
  i32 length;
  i32 forward;
  i32 backward;
  i32 count;
  if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
    japanese = 1;
  }
  while (text[index] >= 0x80 && text[index] <= 0xbf) {
    --index;
  }
  if (text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' &&
      text[index + 1] != ';' && text[index + 1] != ':') {
    return index;
  }
  if (text[index] == '.' && text[index + 1] != '.') {
    return index;
  }
  if (text[index] == '-') {
    return index;
  }
  if (text[index] == ',') {
    return index;
  }
  backward = forward = index;
  count = 0;
  ascii_start = text[index] <= 0x7f;
  length = NuStrLen((char *)text);
  for (;;) {
    ++count;
    if ((japanese && count > 10 && !ascii_start) || count > 30) {
      break;
    }
    if (forward < length - 1) {
      ++forward;
    }
    while (text[forward] >= 0x80 && text[forward] <= 0xbf) {
      ++forward;
    }
    if (backward > 0) {
      --backward;
    }
    while (text[backward] >= 0x80 && text[backward] <= 0xbf) {
      --backward;
    }
    if (text[forward] == ' ' && text[forward + 1] != '!' &&
        text[forward + 1] != '?' && text[forward + 1] != ';' &&
        text[forward + 1] != ':') {
      return forward;
    }
    if (text[forward] == '.' && text[forward + 1] != '.') {
      return forward;
    }
    if (text[forward] == '-') {
      return forward;
    }
    if (text[forward] == ',') {
      return forward;
    }
    if (japanese && ((text[forward] <= 0x7f && !ascii_start) ||
                     (text[forward] >= 0x80 && ascii_start))) {
      if (text[forward] == '~') {
        if (forward > 0 && text[forward - 1] == '~') {
          --forward;
        }
      } else if (forward > 0 && text[forward - 1] == '~' && forward > 1 &&
                 text[forward - 2] != '~') {
        --forward;
      }
      return forward;
    }
    if (((text[backward] == ' ' && text[backward + 1] != '!' &&
          text[backward + 1] != '?' && text[backward + 1] != ';' &&
          text[backward + 1] != ':') ||
         (text[backward] == '.' && text[backward + 1] != '.') ||
         text[backward] == '-' || text[backward] == ',')) {
      return backward;
    }
    if (japanese && ((text[backward] <= 0x7f && !ascii_start) ||
                     (text[backward] >= 0x80 && ascii_start))) {
      ++backward;
      if (text[backward] == '~') {
        if (backward > 0 && text[backward - 1] == '~') {
          --backward;
        }
      } else if (backward > 0 && text[backward - 1] == '~' && backward > 1 &&
                 text[backward - 2] != '~') {
        --backward;
      }
      return backward;
    }
  }
  if (text[index] == '~') {
    if (index > 0 && text[index - 1] == '~') {
      --index;
    }
  } else if (index > 0 && text[index - 1] == '~' && index > 1 &&
             text[index - 2] != '~') {
    --index;
  }
  return index;
}

// FUNCTION: LEGOBATMAN 0x006c3500
void MessageBoxInitMtl(void) {
  MessageMtl = NuMtlCreate(1);
  MessageMtl->b14 = 3;
  MessageMtl->b4 = 1;
  MessageMtl->b16 = 2;
  MessageMtl->b8 = 1;
  MessageMtl->b10 = 1;
  MessageMtl->b18 = 1;
  MessageMtl->b0 = 1;
  NuMtlUpdate((struct numtl_s *)MessageMtl);
  MessageMtlInit = 1;
}

// FUNCTION: LEGOBATMAN 0x006c37a0
void SetUnk00ad7448(i32 v) { g_unk00ad7448 = v; }

VUFNT *NuQFntLoadPtr(char *, char *, i32, i32, VARIPTR *, VARIPTR *);

i32 create_qfont2dlower = 0;

VUFNT *NuQFntDuplicate(VUFNT *, i32, i32, VARIPTR *, VARIPTR *);

i32 create_qfont2dz = 0;

i32 create_qfont3d = 0;

i32 create_qfont3dz = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c37d0
VUFNT *LoadGameFont(char *path, char *texture_path, VARIPTR *buffer,
                    VARIPTR *end, i32 plane) {
  QFont2D = NuQFntLoadPtr(path, texture_path, 4, plane, buffer, end);
  if (QFont2D != NULL) {
    if (create_qfont2dlower != 0) {
      QFont2DLower = NuQFntDuplicate(QFont2D, 4, plane - 1, buffer, end);
    }
    if (create_qfont2dz != 0) {
      QFont2DZ = NuQFntDuplicate(QFont2D, 4, 0x40000, buffer, end);
    }
    if (create_qfont3d != 0) {
      QFont3D = NuQFntDuplicate(QFont2D, 0x18, plane, buffer, end);
    }
    if (create_qfont3dz != 0) {
      QFont3DZ = NuQFntDuplicate(QFont2D, 0x4c, plane, buffer, end);
    }
  }
  return QFont2D;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c38a0
void UnloadGameFont(i32 unused) {
  if (QFont2DLower != NULL) {
    NuQFntDestroy(QFont2DLower);
    QFont2DLower = NULL;
  }
  if (QFont2DZ != NULL) {
    NuQFntDestroy(QFont2DZ);
    QFont2DZ = NULL;
  }
  if (QFont3D != NULL) {
    NuQFntDestroy(QFont3D);
    QFont3D = NULL;
  }
  if (QFont3DZ != NULL) {
    NuQFntDestroy(QFont3DZ);
    QFont3DZ = NULL;
  }
  NuQFntDestroy(QFont2D);
}

i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSet(VUFNT *font);
void NuQFntSetSpaceWidth(VUFNT *font, f32 width);

// FUNCTION: LEGOBATMAN 0x006c3920
void SetQFont2D() {
  NuQFntSetCoordinateSystem(3);
  NuQFntSet(QFont2D);
  NuQFntSetSpaceWidth(QFont2D, 12.0f);
}

extern f32 g_unk0099efec;
extern f32 g_unk0099f028;

// FUNCTION: LEGOBATMAN 0x006c3950
void SetUnk0099efec(f32 a, f32 b) {
  g_unk0099efec = a;
  g_unk0099f028 = b;
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c39b0
i32 SplitTextFindNextWS(u8 *text, i32 position) {
  u8 character = text[position];
check_character:
  if (character == ' ') {
    const u8 next = text[position + 1];
    if (next == '!' || next == '?' || next == ';' || next == ':') {
      goto next_character;
    }
    return position;
  }
  if (character == '\0') {
    return position;
  }
  if (character == '\\' && text[position + 1] == 'n') {
    return position;
  }
next_character:
  ++position;
  character = text[position];
  while (character >= 0x80 && character <= 0xbf) {
    ++position;
    character = text[position];
  }
  goto check_character;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

extern void FUN_006c2150(void *src, u8 *dst);
extern int NuStrLenU(u8 *str);

void NuMemCpy(void *destination, const void *source, u32 count);

void TextDecode(char *source, u8 *destination);

void Text3DStringEncodeFont(u8 *source, u16 *destination, VUFNT *font);

f32 NuQFntPrintLenW(VUFNT *font, u16 *text);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c3a20
extern "C" i32 PcControlWrapText(char *string, f32 max_width) {
  u8 *text = (u8 *)string;
  i32 line_start = 0;
  i32 line_count = 1;
  i32 position = 0;
  i32 previous_break = 0;
  u8 substring[512];
  u8 decoded[512];
  u16 encoded[512];
  f32 width;
  if (max_width <= 0.0f) {
    return -1;
  }
  for (;;) {
    i32 stop = 0;
    width = 0.0f;
    while (width < max_width && !stop) {
      previous_break = position;
      position = SplitTextFindNextWS(text, position);
      i32 length = position - line_start;
      if (length > 511) {
        length = 511;
      }
      NuMemCpy(substring, text + line_start, length);
      substring[length] = 0;
      TextDecode((char *)substring, decoded);
      Text3DStringEncodeFont(decoded, encoded,
                             SmartTextFont ? SmartTextFont : QFont2D);
      width = NuQFntPrintLenW(QFont2D, encoded);
      while (text[position] == ' ') {
        ++position;
      }
      if (!text[position]) {
        stop = 1;
      }
      if (text[position] == '\\' && text[position + 1] == 'n') {
        stop = 1;
      }
    }
    if (!text[position]) {
      break;
    }
    if (text[position] == '\\' && text[position + 1] == 'n') {
      text[position + 1] = ' ';
      previous_break = position + 1;
    }
    if (previous_break == line_start) {
      previous_break = position;
    }
    ++line_count;
    text[previous_break - 1] = '\n';
    line_start = previous_break;
  }
  if (width >= max_width) {
    ++line_count;
    text[previous_break - 1] = '\n';
  }
  return line_count;
}

// FUNCTION: LEGOBATMAN 0x006c3c00
int FUN_006c3c00(void *src) {
  u8 buf[0x200];
  FUN_006c2150(src, buf);
  return NuStrLenU(buf);
}
// write it here

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c3c50
extern "C" void MatrixTextStringEncode(void *font, unsigned char *source,
                                       u16 *destination) {
  u16 character;
  while (*source != '\0') {
    source = NuUnicodeCharFromUTF8(&character, source);
    if (character == '~') {
      if (*source == '\0') {
        break;
      }
      source = NuUnicodeCharFromUTF8(&character, source);
      continue;
    }

    *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
    if (*destination == 0xffff) {
      NuUnicodeCharFromUTF8(&character,
                            (unsigned char *)((char *)("\xe2\x96\xa1")));
      *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
      if (*destination == 0xffff) {
        *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
      }
    }
    ++destination;
  }
  *destination = 0;
}

struct FntEnt006c3f10 {
  u16 id;
  u16 idx;
};
struct FntGlyph006c3f10 {
  char pad0[8];
  f32 f8;
};
struct Fnt006c3f10 {
  char pad0[0xc];
  i32 count;
  char pad10[4];
  f32 f14;
  char pad18[0x34 - 0x18];
  FntGlyph006c3f10 *tab34;
  FntEnt006c3f10 *list38;
};
extern void *g_unk00ad744c;
extern f32 g_unk0099f02c;

struct NumtxMT {
  f32 m[16];
};
void NuMtxMul(struct numtx_s *m, struct numtx_s *m0, struct numtx_s *m1);
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
void NuQFntPushCoordinateSystem(i32 mode);
void NuQFntPopCoordinateSystem(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetScale(VUFNT *font, f32 x, f32 y);
f32 NuQFntPrintLenW(VUFNT *font, u16 *text);
f32 NuQFntHeight(VUFNT *font);
void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntSetICGap(VUFNT *font, f32 gap);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
struct nuvec_s *NuCameraGetAxes2(void);
extern void *g_unk00ad7444;
extern f32 g_unk0099eff8;

// FUNCTION: LEGOBATMAN 0x006c3d00
extern "C" void MatrixText(void *font, unsigned char *text, f32 x, f32 y, f32 z,
                           f32 x_scale, f32 y_scale, u32 alignment, u32 colour,
                           NumtxMT *matrix, i32 camera_relative) {
  u16 encoded[512];
  f32 width;
  f32 height;
  NumtxMT draw_matrix;
  if (text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
    return;
  }
  if (font == NULL) {
    font = g_unk00ad7444;
  }
  if (font == NULL) {
    return;
  }
  NuQFntPushPrintMode(4);
  NuQFntPushCoordinateSystem(4);
  NuQFntSet((VUFNT *)font);
  MatrixTextStringEncode(font, text, encoded);
  NuQFntSetScale((VUFNT *)font, x_scale * g_unk0099eff8,
                 y_scale * g_unk0099eff8);
  width = NuQFntPrintLenW((VUFNT *)font, encoded);
  height = NuQFntHeight((VUFNT *)font);
  y -= height * 0.5;
  if ((alignment & 4) != 0) {
    y -= height * 0.5;
  } else if ((alignment & 1) != 0) {
    y += height * 0.5;
  }
  if ((alignment & 2) == 0) {
    if ((alignment & 8) != 0) {
      x -= width;
    } else {
      x -= width * 0.5;
    }
  }
  if (camera_relative != 0) {
    NuMtxMul((struct numtx_s *)&draw_matrix, (struct numtx_s *)matrix,
             (struct numtx_s *)NuCameraGetAxes2());
  } else {
    draw_matrix = *matrix;
  }
  NuQFntSetMtx((VUFNT *)font, (struct numtx_s *)&draw_matrix);
  NuQFntSetColour((VUFNT *)font, colour);
  NuQFntSetICGap((VUFNT *)font, 2.0f);
  NuQFntMove((VUFNT *)font, x, y, z);
  NuQFntPrintW((VUFNT *)font, encoded);
  NuQFntPopCoordinateSystem();
  NuQFntPopPrintMode();
}

// FUNCTION: LEGOBATMAN 0x006c3f10
void FUN_006c3f10(Fnt006c3f10 *dst, Fnt006c3f10 *src) {
  Fnt006c3f10 *game = dst;
  Fnt006c3f10 *btn = src;
  if (game == NULL) {
    game = (Fnt006c3f10 *)g_unk00ad7434;
  }
  if (btn == NULL) {
    btn = (Fnt006c3f10 *)g_unk00ad744c;
  }
  dst = game;
  src = btn;
  if (dst != NULL && src != NULL) {
    f32 ratio = dst->f14 / src->f14 * g_unk0099f02c;
    for (i32 i = 0; i < src->count; i++) {
      for (i32 j = 0; j < dst->count; j++) {
        if (dst->list38[j].id == src->list38[i].id) {
          if (src->list38[i].id >= 0x531 && src->list38[i].id <= 0x540) {
            f32 v = src->tab34[src->list38[i].idx].f8 * ratio;
            dst->tab34[dst->list38[j].idx].f8 = v;
          }
          break;
        }
      }
    }
  }
}

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4);
int NuPadUnk006d5df0(int i);
extern char g_getbutton_buf[];

// GLOBAL: LEGOBATMAN 0x00851479
extern const char g_str00851479[];
extern "C" void *memset(void *, int, unsigned);
// STUB: LEGOBATMAN 0x006c4020
extern "C" char *_getbutton(int flag, int ctrl) {
  char a[32] = {g_str00851479[0]};
  char b[32] = {g_str00851479[0]};
  int p0 = NuPadUnk006d5df0(0);
  int p1 = NuPadUnk006d5df0(1);
  if (flag != 0 && p0 >= 0) {
    NuStrCpy(a, PcInput_GetInputName(p0, ctrl, 0, 0));
  }
  if (ctrl != 0 && p1 >= 0) {
    NuStrCpy(b, PcInput_GetInputName(p1, ctrl, 0, 0));
  }
  if (a[0] != 0 && b[0] != 0) {
    NuSPrintf(g_getbutton_buf, "~0%s~~ \\ ~0%s~~", a, b);
  } else {
    NuSPrintf(g_getbutton_buf, "~0%s%s~~", a, b);
  }
  return g_getbutton_buf;
}

void DrawMenuButtonPromptsEx(i32, i32, i32, i32, u32, u32, u32, u32);

extern i32 MenuDrawDropShadows;

// FUNCTION: LEGOBATMAN 0x006c4810
void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                      u32 alignment, u32 red, u32 green, u32 blue, u32 alpha) {
  if (MenuDrawDropShadows != 0) {
    f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
    f32 shadow_y = y - sy * 0.015f;
    Text3DEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0,
              (u8)alpha >> 2);
  }
  Text3DEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha, -1,
           0);
}

extern char *g_unk0099e480;
extern char *g_unk0099e484;
extern f32 g_unk0099e3cc;
extern f32 g_unk0099e3c4;
extern f32 g_unk0099f02c;
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
extern "C" i32 PcInput_PortIsUC(i32 port);
extern "C" i32 PcInput_GetValue_0051ff60();

// STUB: LEGOBATMAN 0x006c48f0
void DrawMenuButtonPromptsEx(i32 confirm, i32 cancel, i32 flags, i32 enabled,
                             u32 red, u32 green, u32 blue, u32 alpha) {
  char accept_text[128];
  char cancel_text[128];
  char axes_text[128];
  char *accept = "[[accept]]";
  char *back = "[[back]]";
  char *left = "[[padleft]]";
  char *right = "[[padright]]";
  char **keys;
  i32 device;
  f64 row_delta;
  f32 y;
  f32 scale;
  f64 x;
  device = NuPadUnk006d5df0(PcInput_GetCtrlStringPlayer());
  if (PcInput_PortIsKeyboard(device)) {
    keys = (char **)PcInput_GetValue_0051ff60();
    accept = keys[0x70 / 4];
    back = keys[1];
    left = keys[0x32c / 4];
    right = keys[0x334 / 4];
  }
  if (enabled) {
    NuSPrintf(accept_text, "%s ~0%s", g_unk0099e480, accept);
    NuSPrintf(cancel_text, "%s ~0%s", g_unk0099e484, back);
  } else {
    NuSPrintf(accept_text, "~0$s~~ %s", accept, g_unk0099e480);
    NuSPrintf(cancel_text, "~0%s~~ %s", back, g_unk0099e484);
  }
  if (!PcInput_PortIsUC(device)) {
    NuSPrintf(axes_text, "%s ~0%s~~ / ~0$s", g_unk0099e480, left, right);
  } else {
    NuSPrintf(axes_text, "~0$s~~ %s ~0$s", left, g_unk0099e480, right);
  }

  row_delta = (f64)g_unk0099e3cc * (f64)0.8f * g_unk0099f02c;
  y = (f32)(row_delta - (f64)0.85f);
  y = y + row_delta;
  y = y - 0.05f;
  if (confirm) {
    y = (f32)((f64)y - row_delta);
  }
  if (cancel) {
    y = (f32)((f64)y - row_delta);
  }
  if (flags) {
    y = (f32)((f64)y - row_delta);
  }
  if (confirm) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * g_unk0099e3c4;
    MenuText3DShadow(accept_text, x, y, 1, scale, scale, scale,
                     enabled ? 12 : 6, red, green, blue, alpha);
    row_delta = (f64)g_unk0099e3cc * (f64)0.8f * g_unk0099f02c;
    y = y + row_delta;
  }
  if (cancel) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * g_unk0099e3c4;
    MenuText3DShadow(cancel_text, x, y, 1, scale, scale, scale,
                     enabled ? 12 : 6, red, green, blue, alpha);
    row_delta = (f64)g_unk0099e3cc * (f64)0.8f * g_unk0099f02c;
    y = y + row_delta;
  }
  if (flags) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * g_unk0099e3c4;
    MenuText3DShadow(axes_text, x, y, 1, scale, scale, scale, enabled ? 12 : 6,
                     red, green, blue, alpha);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c4c60
void DrawMenuButtonPrompts(i32 confirm, i32 cancel, i32 enabled, u32 red,
                           u32 green, u32 blue, u32 alpha) {
  DrawMenuButtonPromptsEx(confirm, cancel, 0, enabled, red, green, blue, alpha);
}

void saveloadASCallEachFrame(void);
void FUN_006c16e0(void);
extern i32 saveload_cardchanged;
extern i32 saveload_slotused[];

typedef struct menu_s {     // size 0xe0
  f32 menu_time;            // 0x00
  f32 time_04;              // 0x04
  i16 selected_column;      // 0x08
  i16 selected_row;         // 0x0a
  i16 first_column;         // 0x0c
  i16 first_row;            // 0x0e
  i16 last_column;          // 0x10
  i16 last_row;             // 0x12
  i16 menu;                 // 0x14
  i8 previous_menu;         // 0x16
  i8 flags_17;              // 0x17
  f32 transition_time;      // 0x18
  f32 transition_duration;  // 0x1c
  f32 repeat_up_time;       // 0x20
  f32 repeat_down_time;     // 0x24
  f32 repeat_left_time;     // 0x28
  f32 repeat_right_time;    // 0x2c
  u8 repeat_up_count;       // 0x30
  u8 repeat_down_count;     // 0x31
  u8 repeat_left_count;     // 0x32
  u8 repeat_right_count;    // 0x33
  i32 selected_item;        // 0x34
  i32 selected_item_column; // 0x38
  i32 previous_item;        // 0x3c
  u32 buttons_held;         // 0x40
  u32 buttons_pressed;      // 0x44
  i32 column_count;         // 0x48
  i32 row_count;            // 0x4c
  i32 enter_state;          // 0x50
  i32 up_pressed;           // 0x54
  i32 down_pressed;         // 0x58
  i32 left_pressed;         // 0x5c
  i32 right_pressed;        // 0x60
  i32 confirm_pressed;      // 0x64
  i32 cancel_pressed;       // 0x68
  i32 up_held;              // 0x6c
  i32 down_held;            // 0x70
  i32 left_held;            // 0x74
  i32 right_held;           // 0x78
  u32 start_pressed;        // 0x7c
  u32 select_pressed;       // 0x80
  u32 action_04_pressed;    // 0x84
  u32 action_08_pressed;    // 0x88
  i32 draw_item;            // 0x8c
  f32 item_scale;           // 0x90
  f32 draw_x;               // 0x94
  f32 draw_y;               // 0x98
  f32 draw_z;               // 0x9c
  f32 draw_offset;          // 0xa0
  f32 centre_offset;        // 0xa4
  u8 reserved_a8[4];        // 0xa8
  i32 paused;               // 0xac
  i32 state_b0;             // 0xb0
  i32 state_b4;             // 0xb4
  i32 state_b8;             // 0xb8
  i32 state_bc;             // 0xbc
  i32 state_c0;             // 0xc0
  f32 *item_offsets;        // 0xc4
  f32 item_offset_scale;    // 0xc8
  u8 unknown_00cc[4];       // 0xcc
  f32 item_scale_x;         // 0xd0
  f32 item_spacing;         // 0xd4
  i32 input_disabled;       // 0xd8
  i32 state;                // 0xdc
} MENU;

static i32 slideright = 0;

static i32 slideleft = 0;

static i32 lastslot = 0;

// from saga gameapi/gamemenuall.cpp
// STUB: LEGOBATMAN 0x006c4e70
void APIMenuDrawMemCardSlots(MENU *menu, f32 y) {
  i32 first;
  i32 last;
  i32 count;
  i32 slot;
  i32 highlight;
  i32 red;
  i32 green;
  i32 blue;
  f32 x;
  f32 scale;
  if (slideright > 0) {
    --slideright;
  }
  if (slideleft > 0) {
    --slideleft;
  }
  if (SAVESLOTS > 3) {
    if (menu->selected_column != lastslot) {
      if (lastslot > menu->selected_column) {
        slideright = 10;
      } else {
        slideleft = 10;
      }
      lastslot = menu->selected_column;
    }
    first = menu->selected_column - 1;
    if (slideleft != 0) {
      --first;
    }
    last = menu->selected_column + 1;
    if (slideright != 0) {
      ++last;
    }
  } else {
    first = 0;
    last = SAVESLOTS - 1;
  }
  if (SAVESLOTS <= 6) {
    count = SAVESLOTS;
  } else {
    count = memcard_slotsused;
  }
  slot = first;
  if (SAVESLOTS <= 3) {
    x = (SAVESLOTS - 1) * -0.25;
  } else {
    x = 0.0 - (menu->selected_column - first) * 0.5 - slideright * 0.5 / 10.0 +
        slideleft * 0.5 / 10.0;
  }
  for (; slot <= last; ++slot, x += 0.5) {
    highlight = menu->selected_row == menu->first_row &&
                menu->selected_column == slot && slideleft == 0 &&
                slideright == 0;
    if (slot < 0 || slot > menu->last_column) {
      continue;
    }
    if (slot < count) {
      drawslotinfofn(x, y, highlight, slot);
    } else {
      if (menu->selected_column == count && menu->selected_row == 0) {
        if (menu_flash != 0) {
          red = MENUFLASH0R;
          green = MENUFLASH0G;
          blue = MENUFLASH0B;
        } else {
          red = MENUFLASH1R;
          green = MENUFLASH1G;
          blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
          red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                      MENUFLASH1R * (1.0 - menu_pulsate));
          green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                        MENUFLASH1G * (1.0 - menu_pulsate));
          blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                       MENUFLASH1B * (1.0 - menu_pulsate));
        }
      } else {
        red = MENUENTRYR;
        green = MENUENTRYG;
        blue = MENUENTRYB;
      }
      MenuText3DShadow(apitxt_NEWSAVE, x, y, 1.0f,
                       (f32)(MenuTextScale * (f64)0.85f),
                       (f32)(MenuTextScale * (f64)0.85f), MenuTextScale, 0, red,
                       green, blue, (u8)MenuA);
    }
  }
  if (menu->selected_row == 0) {
    if (menu_flash != 0) {
      red = MENUFLASH0R;
      green = MENUFLASH0G;
      blue = MENUFLASH0B;
    } else {
      red = MENUFLASH1R;
      green = MENUFLASH1G;
      blue = MENUFLASH1B;
    }
    if (menu_pulsate > 0.0f) {
      red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                  MENUFLASH1R * (1.0 - menu_pulsate));
      green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                    MENUFLASH1G * (1.0 - menu_pulsate));
      blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                   MENUFLASH1B * (1.0 - menu_pulsate));
    }
  } else {
    red = MENUENTRYR;
    green = MENUENTRYG;
    blue = MENUENTRYB;
  }
  scale = MenuTextScale + MenuTextScale;
  if (slideleft == 0 && slideright == 0) {
    if (first > 0) {
      MenuText3DShadow("<", -0.8f, y, 1.0f, scale, scale, scale, 0, red, green,
                       blue, (u8)MenuA);
    }
    if (last < menu->last_column) {
      MenuText3DShadow(">", 0.8f, y, 1.0f, scale, scale, scale, 0, red, green,
                       blue, (u8)MenuA);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006c5350
void loadsaveCallEachFrame(void) {
  saveloadASCallEachFrame();
  if (saveload_cardchanged != 0) {
    memcard_cardchanged = 1;
  }
  FUN_006c16e0();
  memcard_slotsused = 0;
  if (saveload_savepresent != 0) {
    i32 i;
    for (i = 0; i < SAVESLOTS; ++i) {
      if (saveload_slotused[i] != 0) {
        ++memcard_slotsused;
      }
    }
  }
}

// Batman's Text3DEx takes two more arguments than saga's.
// FUNCTION: LEGOBATMAN 0x006c53b0
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue) {
  Text3DEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green,
           blue, 128, -1, 0);
}

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                 f32 y_scale, f32 z_scale, u32 alignment,
                                 u8 red, u8 green, u8 blue, f32 max_width,
                                 i32 max_lines, void *message_box,
                                 i32 suppress_draw, u32 alpha, i32 limit,
                                 i32 a18);

// GLOBAL: LEGOBATMAN 0x0099f028
extern f32 STCOORDSCALE;
// GLOBAL: LEGOBATMAN 0x0099efec
extern f32 QFONTSCALEX;
// GLOBAL: LEGOBATMAN 0x0099eff0
extern f32 QFONTSCALEY;
// GLOBAL: LEGOBATMAN 0x0099eff4
extern f32 SmartTextDefaultWidth;
// GLOBAL: LEGOBATMAN 0x00ad697c
extern f32 SmartTextLongestWidth;

i32 NuStrFindPosU(u8 *, i32);

// STUB: LEGOBATMAN 0x006c5410
extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                 f32 y_scale, f32 z_scale, u32 alignment,
                                 u8 red, u8 green, u8 blue, f32 max_width,
                                 i32 max_lines, void *message_box,
                                 i32 suppress_draw, u32 alpha, i32 limit,
                                 i32 a18) {
  typedef struct box_geometry_s {
    f32 reserved;
    f32 x; // 0x4
    f32 y; // 0x8
    f32 z;
    f32 width;  // 0x10
    f32 height; // 0x14
  } BOX_GEOMETRY;

  BOX_GEOMETRY *box = (BOX_GEOMETRY *)message_box;
  i32 widest_line = -1;
  f32 saved_x_scale;
  f32 saved_y_scale;
  f32 draw_x_scale;
  f32 width;
  f32 longest;
  f32 line_height;
  f32 line_y;
  i32 explicit_breaks;
  i32 last_line;
  i32 constrained;
  i32 characters;
  i32 bytes;
  i32 begin;
  i32 line;
  i32 end;
  i32 length;
  i32 next;
  i32 pos;
  unsigned char decoded[512];
  u16 encoded[512];
  unsigned char candidate[512];
  unsigned char lines[15][512];
  if (limit == 0 || (SmartTextFont != NULL ? SmartTextFont : QFont2D) == NULL ||
      text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
    return;
  }

  lines[0][0] = '\0';
  x_scale = TextScaleX * x_scale;
  y_scale = TextScaleY * y_scale;
  saved_x_scale = TextScaleX;
  saved_y_scale = TextScaleY;

  TextScaleX = 1.0f;
  TextScaleY = 1.0f;
  x = STCOORDSCALE * x;
  max_width = STCOORDSCALE * max_width;
  TextDecode(text, decoded);
  Text3DStringEncodeFont(decoded, encoded,
                         (SmartTextFont != NULL ? SmartTextFont : QFont2D));
  NuQFntSet((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                 QFONTSCALEX * x_scale, QFONTSCALEY * y_scale);
  width = NuQFntPrintLenW((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                          encoded);
  line_height = NuQFntHeight((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  NuQFntBaseline((SmartTextFont != NULL ? SmartTextFont : QFont2D));

  if (max_width <= 0.0f) {
    max_width = SmartTextDefaultWidth;
  }

  explicit_breaks = 0;
  for (pos = 0; decoded[pos] != '\0';) {
    if (decoded[pos] == '\\') {
      ++pos;
      if (decoded[pos] == 'n') {
        ++explicit_breaks;
      }
    }
    ++pos;
    while (decoded[pos] >= 0x80 && decoded[pos] <= 0xbf) {
      ++pos;
    }
  }
  last_line = (i32)(width / max_width);
  if (width / (last_line + 1) > max_width * (f64)0.9f) {
    ++last_line;
  }
  constrained = 0;
  if (max_lines > 15) {
    max_lines = 15;
  }
  if (max_lines > 0 && last_line + 1 > max_lines) {
    last_line = max_lines - 1;
    constrained = 1;
  }
  characters = NuStrLenU(decoded);
  bytes = NuStrLen((char *)(decoded));
  longest = 0.0f;
  if (explicit_breaks > 0) {
    for (line = 0; line <= explicit_breaks; ++line) {
      begin = line == 0 ? 0 : end + 3;
      while (decoded[begin] == ' ') {
        ++begin;
      }
      for (end = begin; end < bytes; ++end) {
        if (decoded[end] == '\\' && decoded[end + 1] == 'n') {
          break;
        }
      }
      --end;
      length = end - begin + 1;
      if (length > 511) {
        length = 511;
      }
      NuMemCpy(lines[line], decoded + begin, length);
      lines[line][length] = '\0';
      Text3DStringEncodeFont(lines[line], encoded,
                             (SmartTextFont != NULL ? SmartTextFont : QFont2D));
      width = NuQFntPrintLenW((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                              encoded);
      if (width > longest) {
        longest = width;
        widest_line = line;
      }
    }
    last_line = explicit_breaks;
  } else if (last_line > 0) {
    if ((alignment & 10) != 0 && constrained == 0) {
      end = 0;
      for (line = 0; line <= last_line; ++line) {
        begin = line == 0 ? 0 : end + 1;
        while (decoded[begin] == ' ') {
          ++begin;
        }
        if (line == last_line) {
          end = bytes - 1;
        } else {
          f64 limit = max_width;
          if (limit > 0.0) {
            next = begin;
            do {
              end = next;
              ++next;
              while (decoded[next] == ' ') {
                ++next;
              }
              if (next == bytes) {
                end = next - 1;
                break;
              }
              next = FindNextBreak(decoded, next);
              if (decoded[next] != '-' && decoded[next] != '.' &&
                  decoded[next] != ',') {
                --next;
              }
              while (decoded[next] == ' ') {
                --next;
              }
              length = next - begin + 1;
              if (length > 511) {
                length = 511;
              }
              NuMemCpy(candidate, decoded + begin, length);
              candidate[length] = '\0';
              Text3DStringEncodeFont(
                  candidate, encoded,
                  (SmartTextFont != NULL ? SmartTextFont : QFont2D));
            } while (NuQFntPrintLenW(
                         (SmartTextFont != NULL ? SmartTextFont : QFont2D),
                         encoded) < limit);
          }
        }
        length = end - begin + 1;
        if (length > 511) {
          length = 511;
        }
        NuMemCpy(lines[line], decoded + begin, length);
        lines[line][length] = '\0';
        Text3DStringEncode((char *)(lines[line]), encoded);
        width = NuQFntPrintLenW(
            (SmartTextFont != NULL ? SmartTextFont : QFont2D), encoded);
        if (width > longest) {
          longest = width;
          widest_line = line;
        }
      }
    } else {
      for (line = 0; line <= last_line; ++line) {
        if (line == 0) {
          begin = 0;
        } else {
          begin = FindNearestBreak(
              decoded,
              NuStrFindPosU(decoded, characters / (last_line + 1) * line));
        }
        if (line == last_line) {
          end = bytes;
        } else {
          end = FindNearestBreak(
              decoded, NuStrFindPosU(decoded, characters / (last_line + 1) *
                                                  (line + 1)));
        }
        if (decoded[end] != '-' && decoded[end] != '.' && decoded[end] != ',') {
          --end;
        }
        while (decoded[end] == ' ') {
          --end;
        }
        while (decoded[begin] == ' ' || decoded[begin] == '-' ||
               decoded[begin] == '.' || decoded[begin] == ',') {
          ++begin;
        }
        length = end - begin + 1;
        if (length > 511) {
          length = 511;
        }
        NuMemCpy(lines[line], decoded + begin, length);
        lines[line][length] = '\0';
        Text3DStringEncode((char *)(lines[line]), encoded);
        width = NuQFntPrintLenW(
            (SmartTextFont != NULL ? SmartTextFont : QFont2D), encoded);
        if (width > longest) {
          longest = width;
          widest_line = line;
        }
      }
    }
  } else {
    longest = width;
  }
  if (lines[last_line][0] == '\0') {
    --last_line;
  }
  SmartTextLongestWidth = longest;
  if (max_width < longest) {
    draw_x_scale = max_width / longest * x_scale;
    SmartTextLongestWidth = max_width;
  } else {
    draw_x_scale = x_scale;
  }
  if (box != NULL) {
    NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                   draw_x_scale, y_scale);
    if (widest_line > -1) {
      Text3DStringEncode((char *)(lines[widest_line]), encoded);
      width = NuQFntPrintLenW((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                              encoded);
    } else {
      width = longest;
    }
    box->x = x;
    box->y = y;
    box->width = width;
    box->height = (f32)((last_line + 1) * line_height * -1.0);
  }
  followon_line = 0;
  if (suppress_draw == 0) {
    if (last_line > 0) {
      for (line = 0; line <= last_line; ++line) {
        if ((alignment & TEXT_ALIGN_TOP) != 0) {
          line_y = y + line_height * line;
        } else if ((alignment & TEXT_ALIGN_BOTTOM) != 0) {
          line_y = y - last_line * line_height + line_height * line;
        } else {
          line_y = y - last_line * 0.5f * line_height + line_height * line;
        }
        if (line != 0) {
          followon_line = 1;
        }
        Text3DEx((char *)(lines[line]), x, line_y, z, draw_x_scale, y_scale,
                 z_scale, alignment, red, green, blue, alpha, limit, a18);
        if (limit != -1) {
          limit -= FUN_006c3c00(lines[line]);
          if (limit < 0) {
            limit = 0;
          }
        }
      }
    } else {
      Text3DEx((char *)(decoded), x, y, z, draw_x_scale, y_scale, z_scale,
               alignment, red, green, blue, alpha, limit, a18);
    }
  }
  TextScaleX = saved_x_scale;
  followon_line = 0;
  TextScaleY = saved_y_scale;
}

// FUNCTION: LEGOBATMAN 0x006c5f00
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, u32 alpha) {
  SmartTextExLimit(text, x, y, z, x_scale, y_scale, z_scale, alignment, red,
                   green, blue, max_width, max_lines, message_box,
                   suppress_draw, alpha, -1, 0);
}

#include <stdio.h>

void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32,
                     i32, void *, i32, i32);

extern char *apitxt_NOTENOUGHSPACE;

extern void *FUN_0072e270(void *a, void *b, i32 c, void *d, void *e, void *f);

// FUNCTION: LEGOBATMAN 0x006c6170
void *FUN_006c6170(void *a1, void *a2, void *a3, void *a4, void *a5) {
  g_unk0099f02c = 1.0f;
  void *r = g_unk00ad744c;
  if (r == NULL) {
    r = FUN_0072e270(a1, a2, 4, a5, a3, a4);
    g_unk00ad744c = r;
    if (r != NULL) {
      FUN_006c3f10((Fnt006c3f10 *)g_unk00ad7434, (Fnt006c3f10 *)r);
      r = g_unk00ad744c;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x006c63c0
void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue) {
  MenuSmartTextEx(text, 0.0f, 0.15f, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

extern f32 g_unk0099e3cc;
extern f32 g_unk0099e3dc;
extern f32 g_unk0099e3e0;
extern f32 g_unk0099e3e4;
extern f32 g_unk00ad7314;
extern i32 g_unk00ad735c;
extern i32 g_unk00ad6974;
extern i32 g_unk00ad7358;
extern u8 g_unk00ad7355, g_unk0099e3d7, g_unk0099e3d8, g_unk0099e3d9,
    g_unk00ad7356, g_unk0099e3da, g_unk00ad6970, g_unk00ad6971, g_unk00ad6972,
    g_unk00ad7351, g_unk0099e3d2, g_unk0099e3d3;

// FUNCTION: LEGOBATMAN 0x006c6480
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha) {
  MENU *view = menu;
  f32 scale;
  f32 spacing;
  union {
    u8 byte;
    u32 slot;
  } red, green, blue;

  alpha = alpha > 128 ? 128 : alpha;
  scale = (view->item_scale_x == 0.0f ? g_unk0099e3c4 : view->item_scale_x) *
          g_unk0099e3e0;
  spacing = (view->item_spacing == 0.0f ? g_unk0099e3cc : view->item_spacing) *
            g_unk0099e3e0;
  if (view->item_offsets != NULL) {
    f32 *offs = view->item_offsets;
    Text3DEx2(text,
              (f32)(view->draw_x + (f64)(offs[0] * view->item_offset_scale)),
              (f32)(view->draw_y + (f64)offs[1] * view->item_offset_scale),
              view->draw_z, (f32)((f64)scale * g_unk0099e3dc), scale, scale,
              g_unk00ad735c, 0, 0, 0, alpha >> 2);
  }
  if (view->draw_item >= *(i16 *)((u8 *)view + 0xe) &&
      view->draw_item <= *(i16 *)((u8 *)view + 0x12)) {
    if (view->draw_item == *(i16 *)((u8 *)menu + 0xa)) {
      if (g_unk00ad6974 != 0) {
        red.byte = g_unk00ad7355;
        green.byte = g_unk0099e3d7;
        blue.byte = g_unk0099e3d8;
      } else {
        red.byte = g_unk0099e3d9;
        green.byte = g_unk00ad7356;
        blue.byte = g_unk0099e3da;
      }
      if (g_unk00ad7314 > 0.0f) {
        red.byte = (u8)(g_unk00ad7355 * (f64)g_unk00ad7314 +
                        g_unk0099e3d9 * (1.0 - g_unk00ad7314));
        green.byte = (u8)(g_unk0099e3d7 * (f64)g_unk00ad7314 +
                          g_unk00ad7356 * (1.0 - g_unk00ad7314));
        blue.byte = (u8)(g_unk0099e3d8 * (f64)g_unk00ad7314 +
                         g_unk0099e3da * (1.0 - g_unk00ad7314));
      }
    } else if (g_unk00ad7358 != 0) {
      red.byte = g_unk00ad6971;
      green.byte = g_unk00ad6972;
      blue.byte = g_unk00ad6970;
    } else {
      red.byte = g_unk00ad7351;
      green.byte = g_unk0099e3d2;
      blue.byte = g_unk0099e3d3;
    }
    if (view->item_offsets != NULL) {
      FUN_006c2fd0(text, view->draw_x, view->draw_y, view->draw_z,
                   (f32)((f64)scale * g_unk0099e3dc), scale, scale,
                   g_unk00ad735c, red.slot, green.slot, blue.slot, alpha);
    } else {
      MenuSmartTextEx(text, view->draw_x, view->draw_y, view->draw_z,
                      (f32)((f64)scale * g_unk0099e3dc), scale, scale,
                      g_unk00ad735c, red.slot, green.slot, blue.slot,
                      g_unk0099e3e4, 1, NULL, 0, alpha);
    }
  }
  ++view->draw_item;
  view->draw_y += spacing;
  g_unk00ad7358 = 0;
  g_unk00ad735c = 0;
  g_unk0099e3dc = 1.0f;
  g_unk0099e3e0 = 1.0f;
}

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c6870
void APIMenuDrawGameState(f32 x, f32 y, i32 highlight, i32 slot) {
  char label[32];
  i32 red;
  i32 green;
  i32 blue;
  if (highlight != 0) {
    if (menu_flash != 0) {
      red = MENUFLASH0R;
      green = MENUFLASH0G;
      blue = MENUFLASH0B;
    } else {
      red = MENUFLASH1R;
      green = MENUFLASH1G;
      blue = MENUFLASH1B;
    }
    if (menu_pulsate > 0.0f) {
      red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                  MENUFLASH1R * (1.0 - menu_pulsate));
      green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                    MENUFLASH1G * (1.0 - menu_pulsate));
      blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                   MENUFLASH1B * (1.0 - menu_pulsate));
    }
  } else {
    red = MENUFLASH1R;
    green = MENUFLASH1G;
    blue = MENUFLASH1B;
  }
  sprintf(label, "%s %i", apitxt_SLOT, slot + 1);
  MenuText3DShadow(label, x, y, 1.0f, MenuTextScale, MenuTextScale,
                   MenuTextScale, 0, red, green, blue, (u8)MenuA);
  if (saveload_slotused[slot] != 0) {
    MenuSmartTextEx(apitxt_PRESENT, x, (f32)(y + MenuTextScale * 0.5), 1.0f,
                    MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 0.4f, 2, NULL, 0, MenuA);
  } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
    MenuSmartTextEx(apitxt_EMPTY, x, (f32)(y + MenuTextScale * 0.5), 1.0f,
                    MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 0.4f, 2, NULL, 0, MenuA);
  } else {
    MenuSmartTextEx(apitxt_NOSPACE, x, (f32)(y + MenuTextScale * 0.5), 1.0f,
                    MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUWARNR,
                    MENUWARNG, MENUWARNB, 0.4f, 2, NULL, 0, MenuA);
  }
}

// FUNCTION: LEGOBATMAN 0x006c6b90
static void MenuDrawNotEnoughSpaceMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_NOTENOUGHSPACE, 0.0f, 0.3f, 1.0f, scale, scale, scale,
                  0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                  MenuA);
}

void SmartTextEx2(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32,
                  i32, void *, i32, u32);

VUFNT *SmartTextFont = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c5f80
void SmartTextEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                  i32 max_lines, void *box, i32 suppress, u32 alpha) {
  VUFNT *saved_font = SmartTextFont;
  if (QFont2DLower != NULL) {
    SmartTextFont = QFont2DLower;
  }
  SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width,
              max_lines, box, suppress, alpha);
  SmartTextFont = saved_font;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c6010
extern "C" void SmartTextExDrop(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                                u8 green, u8 blue, f32 max_width, i32 max_lines,
                                void *message_box, i32 suppress_draw,
                                u32 alpha) {
  SmartTextEx2(text, x - x_scale * 0.007f, y - y_scale * 0.01f, z, x_scale,
               y_scale, z_scale, alignment, 0, 0, 0, max_width, max_lines,
               message_box, suppress_draw, alpha);
  SmartTextEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green,
              blue, max_width, max_lines, message_box, suppress_draw, alpha);
}

i32 MenuDrawDropShadows = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c61d0
void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                     u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha) {
  if (MenuDrawDropShadows != 0) {
    f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
    f32 shadow_y = y - sy * 0.015f;
    SmartTextEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0,
                 max_width, max_lines, box, suppress, alpha >> 2);
  }
  SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width,
              max_lines, box, suppress, alpha);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c73e0
void MenuDrawNotEnoughSpace(MENU *menu) {
  char message[1024];
  if (0) {
    sprintf(message, "");
  }
  MenuDrawNotEnoughSpaceMessage();
}

extern char *apitxt_FORMATTING;

extern char *apitxt_FORMATTINGCOMPLETE;

static void MenuDrawFormattedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_FORMATTINGCOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                  NULL, 0, MenuA);
}

static void MenuDrawFormattingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_FORMATTING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static i32 MenuFormattingResultShown = 0;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7400
extern "C" void MenuDrawFormatting(MENU *menu) {
  if (memcard_formatting != 0 || memcard_formatme != 0 ||
      memcard_formatmessage_delay > 0.0f) {
    MenuFormattingResultShown = 0;
    MenuDrawFormattingMessage();
    return;
  }
  if (memcard_formatfailed != 0) {
    if (MenuFormattingResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuFormattingResultShown = 1;
    }
    return;
  }
  if (MenuFormattingResultShown == 0) {
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuFormattingResultShown = 1;
  }
  MenuDrawFormattedMessage();
}

extern char *apitxt_DELETING;

extern char *apitxt_DELETECOMPLETE;

static void MenuDrawDeletedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_DELETECOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale, scale,
                  0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                  MenuA);
}

static void MenuDrawDeletingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_DELETING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static i32 MenuDeleteResultShown = 0;

static u8 MENUHEADERB = 0xff;

static i32 header_b = 0;

static u8 MENUHEADERG = 0x7f;

static i32 header_g = 0;

static u8 MENUHEADERR = 0;

static i32 header_r = 0;

extern i32 MenuDisableHeaders;
extern char MenuHeader[];
extern f32 MenuTopY;
// FUNCTION: LEGOBATMAN 0x006c62e0
void DrawMenuHeader(void) {
  if (MenuDisableHeaders == 0) {
    MenuSmartTextEx(MenuHeader, 0, MenuTopY, 1, MenuTextScale, MenuTextScale,
                    MenuTextScale, 0, (u8)header_r, (u8)header_g, (u8)header_b,
                    1.2f, 1, NULL, 0, MenuA);
  }
}

int NuStrCpy(char *dst, const char *src);

extern char *apitxt_DELETEGAME;

extern char MenuHeader[64];

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7490
void MenuDrawDeleting(MENU *menu) {
  NuStrCpy(MenuHeader, apitxt_DELETEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (memcard_deleteneeded != 0 || memcard_deletestarted != 0 ||
      memcard_deletemessage_delay > 0.0f) {
    MenuDeleteResultShown = 0;
    MenuDrawDeletingMessage();
  } else if (memcard_deletefailed != 0) {
    if (MenuDeleteResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuDeleteResultShown = 1;
    }
  } else {
    if (MenuDeleteResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuDeleteResultShown = 1;
    }
    MenuDrawDeletedMessage();
  }
}

extern char *apitxt_GAMESAVING;

extern char *apitxt_FAILEDTOSAVE;

extern char *apitxt_FAILEDTOOVERWRITE;

extern char *apitxt_GAMESAVED;

static void MenuDrawSavedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_GAMESAVED, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static void MenuDrawSaveFailedMessage(void) {
  f32 scale = MenuTextScale;
  if (Menu_Overwriteflag != 0) {
    MenuSmartTextEx(apitxt_FAILEDTOOVERWRITE, 0.0f, 0.0f, 1.0f, scale, scale,
                    scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                    NULL, 0, MenuA);
  } else {
    MenuSmartTextEx(apitxt_FAILEDTOSAVE, 0.0f, 0.0f, 1.0f, scale, scale, scale,
                    0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                    MenuA);
  }
}

static void MenuDrawSavingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_GAMESAVING, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static i32 MenuSaveResultShown = 0;

extern char *apitxt_SAVEGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c75f0
void MenuDrawSaving(MENU *menu) {
  NuStrCpy(MenuHeader, apitxt_SAVEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (memcard_saveneeded != 0 || memcard_savestarted != 0 ||
      memcard_savemessage_delay > 0.0f) {
    MenuSaveResultShown = 0;
    MenuDrawSavingMessage();
  } else if (memcard_savefailed != 0) {
    if (MenuSaveResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuSaveResultShown = 1;
    }
    MenuDrawSaveFailedMessage();
  } else {
    if (MenuSaveResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuSaveResultShown = 1;
    }
    MenuDrawSavedMessage();
  }
}

extern char *apitxt_CANCEL;

void DrawMenuEntryEx(MENU *, char *, u8);

extern char *apitxt_RETRY;

extern f32 MENUDY;

extern f32 MENUBOTY;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c77d0
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy,
                          f32 sz, i32 align, i32 red, i32 green, i32 blue,
                          f32 max_width, i32 center) {
  SmartTextEx(text, x, y, z, sx, sy, sz, align, red, green, blue, max_width,
              center, NULL, 0, 128);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7840
extern "C" void DrawMenuEntry(MENU *menu, char *text) {
  DrawMenuEntryEx(menu, text, MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7970
void MenuDrawNoMemoryCard(MENU *menu) {
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_RETRY, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_CANCEL, (u8)MenuA);
}

extern char *apitxt_NO;

extern char *apitxt_YES;

extern char *apitxt_CONFIRMDELETE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c79f0
void MenuDrawDeleteConfirm(MENU *menu) {
  MenuSmartTextEx(apitxt_CONFIRMDELETE, 0.0f, 0.0f, 1.0f, MenuTextScale,
                  MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                  MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u32, u32, u32,
                      u32);

extern char *apitxt_CONFIRMLOAD;

extern char *apitxt_LOADGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7d40
void MenuDrawLoadConfirm(MENU *menu) {
  NuStrCpy(MenuHeader, apitxt_LOADGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  MenuText3DShadow(apitxt_CONFIRMLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale,
                   MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                   MENUNORMALB, (u8)MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

extern char *apitxt_DOYOUWANTTOABORTFORMAT;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c8000
void MenuDrawFormatCancel(MENU *menu) {
  MenuSmartTextEx(apitxt_DOYOUWANTTOABORTFORMAT, 0.0f, -0.3f, 1.0f,
                  MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                  MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c8d20
void Unk_006c8d20(void) {}

// FUNCTION: LEGOBATMAN 0x006c8d40
void Unk_006c8d40(void) {}

// FUNCTION: LEGOBATMAN 0x006c8d50
void Unk_006c8d50(void) {}
