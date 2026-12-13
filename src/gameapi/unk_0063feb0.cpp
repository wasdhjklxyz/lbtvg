// gameapi/unk_0063feb0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0063feb0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063ff50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0063feb0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// TCS layout, from saga-pc legoapi/menus/screens/store.h
struct COLLECTID {              // size 0x1c
  i16 id;                       // 0x00
  u8 type;                      // 0x02
  u8 area_index;                // 0x03
  u32 price;                    // 0x04
  u8 can_buy;                   // 0x08
  u8 counts_towards_completion; // 0x09
  u16 gold_bricks;              // 0x0a

  union { // size 0x10
    char cheat_code[16];

    struct {               // size 0x10
      u8 grid_reserved[8]; // 0x0c
      f32 grid_x;          // 0x14
      f32 grid_y;          // 0x18
    };
  }; // 0x0c
};

// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s {     // size 0x18
  struct COLLECTID *list; // 0x00
  u16 count_x;            // 0x04
  u16 count_y;            // 0x06
  void *unknown_8;        // 0x08
  void *field_c;          // 0x0c
  f32 unknown_10;         // 0x10
  f32 unknown_14;         // 0x14
};

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOBATMAN 0x00640700
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y) {
  i32 i;

  for (i = 0; i < collection->count_y; i++) {
    if (collection->list[i].id == id) {
      *x = ((float *)&collection->list[i].cheat_code[8])[0];
      *y = ((float *)&collection->list[i].cheat_code[8])[1];
      return;
    }
  }
}
