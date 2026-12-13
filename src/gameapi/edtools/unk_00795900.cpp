// gameapi/edtools/unk_00795900.cpp: TU of unknown name between
// job_occlusion.cpp and edstring.cpp, found by its header-static copies (the
// functions after them are not matched yet).

#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h/
// numtx_inline_unk.h).
// FUNCTION: LEGOBATMAN 0x00795900
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00795920
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00795960
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x00795980
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00795a20
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00795a30
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00795a50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00795a70
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795a80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795aa0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795ac0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00795ae0
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795b00
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795b30
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795b60
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00795bc0
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x00795bd0
static void NuMtxSetTransInline(f32 *m, f32 *v);

#include "../../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  f32 Dot(const VuVec &other) const;
#endif
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795c00
void VuVec::SetUnitY() {
  x = 0.0f;
  y = 1.0f;
  z = 0.0f;
  w = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795c10
void VuVec::SetUnitZ() {
  x = 0.0f;
  y = 0.0f;
  z = 1.0f;
  w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00795c70
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x00795ce0
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00795900(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = (f32)NuAngSubInline(i, (i32)a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVec4ZeroW1Inline(v + 12);
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
  NuVecScaleInline(v + 8, v, a);
  v[6] = NuVecDotInline(v, v + 4);
  v[7] = NuVecMagSqrInline(v);
  v[48] = NuVecMagInline(v);
  NuMtxCopyInline(v + 32, v + 16);
  NuVecMtxTransformInline(v, v + 4, v + 8);
  NuMtxSetTransInline(v + 16, v);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00795c70(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00795ce0(f32 *v, i32 i) {
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
}

#define EDDRAW_PRIM_TRIANGLES 3

#define EDDRAW_PRIM_LINES 2

#define EDDRAW_PRIM_NONE 0

void NuPrim3DEnd(void);

extern i32 NewPrim;

#include <stddef.h>

// TCS layout, from saga-pc editor/edlevelall.h
struct EdString { // size 0x4
  char *data;     // 0x0

  EdString() : data(NULL) {}

  void Set(const char *value);
  ~EdString();
  i32 RoundedCapacity(i32 size);
  char *GetText();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795df0
char *EdString::GetText() {
  if (data != NULL) {
    return data + 1;
  }
  return NULL;
}

#include <string.h>

// TCS layout, from saga-pc editor/edlevelall.cpp
struct MemoryBuffer { // size 0x10

  MemoryBuffer() {
    position = NULL;
    end = NULL;
  }

  MemoryBuffer(VARIPTR *begin, VARIPTR *finish) {
    position = begin;
    end = finish;
    used = 0;
    remaining = finish->addr - begin->addr;
  }

  void Set(VARIPTR *begin, VARIPTR *finish) {
    position = begin;
    end = finish;
    used = 0;
    remaining = end->addr - position->addr;
  }

  VARIPTR *position; // 0x0
  VARIPTR *end;      // 0x4
  u32 used;          // 0x8
  u32 remaining;     // 0xc

  VARIPTR *GetPosition();
  VARIPTR *GetEnd();
  u32 GetRemaining();

  void *Allocate(u32 size) {
    void *allocation = NULL;
    if (size < end->addr - position->addr) {
      position->addr = (position->addr + 15) & ~15;
      allocation = position->void_ptr;
      position->addr += size;
      memset(allocation, 0, size);
      used += size;
      remaining -= size;
    }
    return allocation;
  }

  void *Allocate(u32 size, u32 alignment, i32 clear) {
    void *allocation = NULL;
    if (size < end->addr - position->addr) {
      position->addr = (position->addr + alignment - 1) & ~(alignment - 1);
      allocation = position->void_ptr;
      position->addr += size;
      if (clear) {
        memset(allocation, 0, size);
      }
      used += size;
      remaining -= size;
    }
    return allocation;
  }
};

// TCS layout, from saga-pc editor/edlevelall.h
class EdStream { // size 0x20
public:
  EdStream();

  EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
    memory_buffer = buffer;
    secondary_buffer = secondary;
    mode = 0;
    swap_endianness = 0;
    flags = 0;
  }

  virtual ~EdStream() {}

  virtual i32 Eat(i32, i32) = 0;
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
  /* MSVC lays overloaded virtuals out in reverse declaration order, so
   * SerialiseString(char *, i32) lands in slot 5 (+0x14). */
  virtual i32 SerialiseString(char *text, i32 count) = 0;
  virtual i32 SerialiseString(char **text) = 0;
  virtual i32 SerialiseString(char **text, i32 count) = 0;
  virtual char const *BeginBlock(char const *name) = 0;
  virtual void EndBlock() = 0;
  i32 SerialiseU8(u8 &value);
  i32 SerialiseI32(i32 &value);

  EdStream(MemoryBuffer *buffer);
  i32 GetMode();
  i32 HasFlags(i32 mask);
  void SetMemoryBuffer(MemoryBuffer *buffer);
  i32 SerialiseInt32(i32 &value);
  i32 SerialiseByte(u8 &value);

  i32 version;                    // 0x04
  i32 mode;                       // 0x08
  i32 swap_endianness;            // 0x0c
  i32 led_file;                   // 0x10
  MemoryBuffer *memory_buffer;    // 0x14
  MemoryBuffer *secondary_buffer; // 0x18
  i32 flags;                      // 0x1c
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795e70
void EdStream::SetMemoryBuffer(MemoryBuffer *buffer) { memory_buffer = buffer; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795f20
i32 EdStream::HasFlags(i32 mask) { return (flags & mask) != 0; }

// TCS layout, from saga-pc editor/edlevelall.h
class Placeable { // size 0x18
public:
  i16 scene_id;    // 0x04
  i16 led_file;    // 0x06
  i32 attributes;  // 0x08
  EdString name;   // 0x0c
  EdString params; // 0x10
  u32 reserved_14; // 0x14

  static i16 CurrentLedFile;

  Placeable()
      : scene_id(0), led_file(CurrentLedFile), attributes(0), reserved_14(0) {}

  virtual ~Placeable();

  virtual Placeable *Clone(i32) const { return NULL; }

  virtual void Reset() {}

  virtual const char *GetName() const {
    const char *value = name.data ? name.data + 1 : NULL;
    return value ? value : "No Name";
  }

  virtual void SetName(const char *value) { name.Set(value); }

  virtual f32 GetRadius() const { return 1.0f; }

  virtual const struct VuMtx *GetInitialTransform() const { return NULL; }

  virtual void SetInitialTransform(const struct VuMtx *) {}

  virtual const struct VuMtx *GetCurrentTransform() const { return NULL; }

  virtual void SetCurrentTransform(const struct VuMtx *) {}

  virtual const struct VuVec *GetInitialPosition() const;
  virtual void SetInitialPosition(const struct VuVec *position);
  virtual const struct VuVec *GetCurrentPosition() const;
  virtual void SetCurrentPosition(const struct VuVec *position);

  virtual void Render(const struct VuMtx *) const {}

  i32 GetSceneId();
  i32 GetAttributes();
  void SetAttributes(i32 value);
  char *GetParams();
  i32 GetLedFile();
  void SetLedFile(i16 value);
  void SetParams(const char *value);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796230
char *Placeable::GetParams() { return params.data ? params.data + 1 : NULL; }

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796bb0
void EdDrawEnd(void) {
  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrim3DEnd();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
}
