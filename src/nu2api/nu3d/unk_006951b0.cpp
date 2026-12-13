// nu2api/nu3d/unk_006951b0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006951b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006951b0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// TCS layout, from saga-pc gamelib/util/CRC16.h
class CRC16 {
public:
  CRC16();
  static u32 hash(const unsigned char *, i32);
  static u32 hashInverse(const unsigned char *, i32);
};

extern u32 CRC16TablePC[256];

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOBATMAN 0x00695b90
u32 CRC16::hash(const unsigned char *data, i32 length) {
  i32 crc = 0xffff;
  for (i32 i = 0; i < length; ++i) {
    crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *data++) & 0xff]) & 0xffff;
  }
  return crc;
}

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOBATMAN 0x00695bd0
u32 CRC16::hashInverse(const unsigned char *data, i32 length) {
  data += length;
  i32 crc = 0xffff;
  for (i32 i = 0; i < length; ++i) {
    crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *--data) & 0xff]) & 0xffff;
  }
  return crc;
}
