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

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b720
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product,
                  const char *icon, const char *title, i32 flags) {
  saveload_getinfo();
  saveload_status = 1;
  saveload_autosave = -1;
}
