// gameapi/edtools, file unknown: EdRef (saga edtoolsall.cpp), between
// edstring.cpp and edspecial.cpp.

#include "../../nu2api/nucore/common.h"
#include "edref_unk.h"

void *NuMemCpy(void *dst, const void *src, u32 size);

// saga: EdType (0x10 bytes here).
struct EdType {
  char *name; // 0x0
  i32 size;   // 0x4
  u8 pad8[0x10 - 8];
};

// theRegistry's type table.
// GLOBAL: LEGOBATMAN 0x009a9308
extern EdType *g_unk009a9308;
// GLOBAL: LEGOBATMAN 0x009a9328
extern i32 g_unk009a9328;
// GLOBAL: LEGOBATMAN 0x02a125fc
extern i32 g_unk02a125fc; // a type id accepted for g_unk02a12600 (saga: VuVec)
// GLOBAL: LEGOBATMAN 0x02a12600
extern i32 g_unk02a12600; // saga: EdType_NuVec

i32 Unk007958e0(char *a, ...); // empty in the release build

static inline EdType *GetType(i32 id) {
  if (id >= 0 && id < g_unk009a9328)
    return &g_unk009a9308[id];
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079d510
void EdRef::CheckType(i32 requested_type) {
  if (requested_type == type_id ||
      (type_id == g_unk02a12600 && requested_type == g_unk02a125fc))
    return;
  EdType *requested = GetType(requested_type);
  EdType *own = GetType(type_id);
  Unk007958e0(requested->name, own->name);
}

// FUNCTION: LEGOBATMAN 0x0079d580
i32 EdRef::GetTypeSize(i32 requested_type, i32 data_size) {
  CheckType(requested_type);
  i32 type_size = size;
  if (type_size <= 0)
    type_size = GetType(type_id)->size;
  if (data_size > 0 && type_size > data_size)
    type_size = Unk007958e0(GetType(type_id)->name, type_size);
  return type_size;
}

// FUNCTION: LEGOBATMAN 0x0079d600
void EdRef::GetMemberData(void *object, i32 requested_type, void *data,
                          i32 data_size) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(data, member, type_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0079d640
void EdRef::SetMemberData(void *object, i32 requested_type, void *data,
                          i32 data_size, i16 *changed) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(member, data, type_size);
  }
}

#include <string.h>

#include <stddef.h>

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

// TCS layout, from saga-pc editor/edlevelall.h
class EditorSettings { // size 0xc
public:
  EditorSettings();
  virtual ~EditorSettings();
  void AddMenuItems(struct eduimenu_s *menu);
  void Serialise(EdStream &stream);
  f32 cursor_radius; // 0x4
  i32 snap_terrain;  // 0x8
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079e200
void EditorSettings::Serialise(EdStream &stream) {
  stream.SerialiseBuffer(&cursor_radius, sizeof(cursor_radius), 1);
  stream.SerialiseBuffer(&snap_terrain, sizeof(snap_terrain), 1);
}
