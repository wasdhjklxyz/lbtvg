// batman/unk_0067aeb0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067aeb0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067aeb0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

#include <stdio.h>

extern char *fullslotname(i32);

extern i32 saveload_slotcode[6];

extern i32 saveload_slotused[6];

extern i32 saveload_savepresent;

#include <string.h>
extern char g_savePath1[];
extern char g_savePath2[];
extern void PcCreateUserFolder(char *path);
extern void _NuFileCreateDir(char *path);

// STUB: LEGOBATMAN 0x0067af40
void FUN_0067af40(char *unused) {
  char *p;
  int i;
  char c;
  PcCreateUserFolder(g_savePath1);
  p = g_savePath1;
  p = (char *)((unsigned)p + 0xffffffffu);
  do {
    c = p[1];
    p++;
  } while (c);
  memcpy(p, "Saved Games", 12);
  i = 0;
  do {
    c = g_savePath1[i];
    g_savePath2[i] = c;
    i++;
  } while (c);
  _NuFileCreateDir(g_savePath2);
}

extern char g_savePath3[];
extern char g_saveGameName[];
extern i32 g_unk0094d3ac;

// STUB: LEGOBATMAN 0x0067afa0
char *FUN_0067afa0(i32 slot) {
  char *p;
  int i;
  char c;
  PcCreateUserFolder(g_savePath1);
  p = g_savePath1;
  p += -1;
  do {
    c = p[1];
    p++;
  } while (c);
  memcpy(p, "Saved Games", 12);
  i = 0;
  do {
    c = g_savePath1[i];
    g_savePath3[i] = c;
    i++;
  } while (c);
  strcat(g_savePath3, "\\");
  sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk0094d3ac);
  strcat(g_savePath3, g_saveGameName);
  return g_savePath3;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b120
i32 saveload_getinfo(void) {
  i32 count;
  i32 slot;
  char *path;
  FILE *file;
  saveload_savepresent = 0;
  count = 0;
  for (slot = 0; slot < 6; ++slot) {
    saveload_slotused[slot] = 0;
    saveload_slotcode[slot] = 0;
    path = fullslotname(slot);
    file = fopen(path, "rb");
    if (file != NULL) {
      ++count;
      saveload_slotused[slot] = 1;
      fseek(file, -4, SEEK_END);
      fread(&saveload_slotcode[slot], 4, 1, file);
      saveload_savepresent = 1;
      fclose(file);
    }
  }
  return count;
}

extern i32 saveload_autosave;

extern i32 saveload_status;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b230
i32 saveloadCheckSlotsUsed(void) {
  i32 used = 0;
  i32 slot;
  char *name;
  FILE *file;
  for (slot = 0; slot < 6; ++slot) {
    name = fullslotname(slot);
    file = fopen(name, "rb");
    if (file != NULL) {
      ++used;
      fclose(file);
    }
  }
  return used;
}

#include "../nu2api/nucore/nuapi_unk.h"

#include <windows.h>

static i32 statuswait;

static u32 savetimer;

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size);

i32 SaveloadPending = 0;

i32 saveload_slotid = 0;

i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash);

struct PC_SAVE_HEADER {
  i32 magic;
  i32 version;
  i32 size;
  i32 reserved_0c;
  i32 reserved_10;
  i32 api_data_size;
  char metadata[16];
  char pad28[0x2028 - 0x28];
};

extern "C" void NuMemCpy(void *destination, const void *source, u32 count);
extern "C++" i32 FUN_00529c10(void);
extern "C++" i32 FUN_00529c20(void);
extern char g_unk009d1340[];
extern i32 g_unk0094d3a4;
extern i32 g_unk0094d3a4;

// STUB: LEGOBATMAN 0x0067b270
i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash) {
  PC_SAVE_HEADER header;
  char date_time[1024];
  char time[64];
  char *name;
  FILE *file;
  if (saveload_slotused[slot] == 0) {
    FUN_0067af40((char *)slot);
  }
  name = FUN_0067afa0(slot);
  file = fopen(name, "wb");
  memset(&header, 0, sizeof(header));
  header.magic = 0x52474d48;
  header.version = 1;
  header.size = sizeof(header);
  header.reserved_0c = 0;
  header.reserved_10 = 0;
  header.api_data_size = FUN_00529c10();
  NuMemCpy(header.metadata, g_unk009d1340, 16);
  *(u16 *)(header.pad28 + 0x100c) = 0;
  GetDateFormatA(LOCALE_USER_DEFAULT, 0, (SYSTEMTIME *)0, (LPCSTR)0, date_time,
                 64);
  strcat(date_time, " ");
  GetTimeFormatA(LOCALE_USER_DEFAULT, 0, (SYSTEMTIME *)0, (LPCSTR)0, time, 64);
  strcat(date_time, time);
  MultiByteToWideChar(0, 0, date_time, 1024, (LPWSTR)(header.pad28), 1024);
  MultiByteToWideChar(0, 0, (char *)g_unk0094d3a4, 1024,
                      (LPWSTR)(header.pad28 + 0x800), 1024);
  sprintf(date_time, "Save Slot %d", slot);
  MultiByteToWideChar(0, 0, date_time, 1024, (LPWSTR)(header.pad28 + 0x1000),
                      1024);
  fwrite(&header, sizeof(header), 1, file);
  if (FUN_00529c20() != 0) {
    fwrite((void *)FUN_00529c20(), FUN_00529c10(), 1, file);
  }
  fwrite(buffer, size, 1, file);
  fwrite(&hash, 4, 1, file);
  fclose(file);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0067b4d0
i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size) {
  PC_SAVE_HEADER header;
  char *name = fullslotname(slot);
  FILE *file = fopen(name, "rb");
  if (file != NULL) {
    fread(&header, sizeof(header), 1, file);
    if (header.api_data_size != 0) {
      fseek(file, header.api_data_size, SEEK_CUR);
    }
    fread(buffer, size, 1, file);
    fclose(file);
    return 1;
  }
  return 0;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b5e0
void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash) {
  SaveloadPending = 1;
  savetimer = GetTickCount();
  saveload_status = 11;
  PCSaveSlot(slot, buffer, size, hash);
  saveload_autosave = slot;
  saveload_slotid = slot;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b630
void saveloadASLoad(i32 slot, void *buffer, i32 size) {
  u32 tick;
  saveload_status = 7;
  saveloadLoadSlot(slot, buffer, size);
  SaveloadPending = 1;
  tick = GetTickCount();
  saveload_slotid = slot;
  saveload_autosave = slot;
  savetimer = tick;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b680
void saveloadASCallEachFrame(void) {
  if (statuswait != 0 && (i32)(GetTickCount() - savetimer) > 1000) {
    statuswait = 0;
    saveload_getinfo();
    saveload_status = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0067b6c0
void Unk_0067b6c0(void) {}

int sprintf(char *buf, const char *fmt, ...);
extern "C++" void Unk_00743174(char *s);
// GLOBAL: LEGOBATMAN 0x0094d3ac
extern i32 g_unk0094d3ac;
// GLOBAL: LEGOBATMAN 0x00ad3450
extern char g_saveGameName[];
// GLOBAL: LEGOBATMAN 0x00ad3408
extern i32 g_saveSlot;
// GLOBAL: LEGOBATMAN 0x0096901c
extern i32 g_saveSlotPrev;

// FUNCTION: LEGOBATMAN 0x0067b6d0
void SaveGame_SetSlotName(i32 slot) {
  sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk0094d3ac);
  Unk_00743174(g_saveGameName);
  g_saveSlot = slot;
  if (g_saveSlotPrev == slot) {
    g_saveSlotPrev = -1;
  }
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b720
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product,
                  const char *icon, const char *title, i32 flags) {
  saveload_getinfo();
  saveload_status = 1;
  saveload_autosave = -1;
}

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b740
i32 saveloadAutoSave(void *buffer, i32 size, u32 hash) {
  if (saveload_autosave == -1 || saveload_autosave >= 6) {
    return 0;
  }
  saveloadASSave(saveload_autosave, buffer, size, hash);
  return 1;
}
