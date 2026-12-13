// gameapi/edtools, file unknown: EdRef::GetMemberObject (saga
// edtoolsall.cpp), between edstring.cpp and edspecial.cpp.

#include "../../nu2api/nucore/common.h"
#include "edref_unk.h"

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

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799360
void SerialiseString(EdStream &stream, void *data, i32 count) {
  stream.SerialiseString(static_cast<char *>(data), count);
}

// FUNCTION: LEGOBATMAN 0x007994c0
void *EdRef::GetMemberObject(void *object) {
  void *member = (u8 *)object + member_offset;
  if (member != 0) {
    if (attributes & 0x40000000)
      return *(void **)member;
    return member;
  }
  return 0;
}

// TCS layout, from saga-pc editor/edlevelall.h
class EdInputStream : public EdStream {
public:
  EdInputStream() { mode = 1; }

  EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary);

  virtual ~EdInputStream() {}

  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799de0
EditorSettings::EditorSettings() {
  cursor_radius = 1.0f;
  snap_terrain = 1;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b1d0
i32 EdInputStream::SerialiseString(char **text, i32 count) {
  if (*text != NULL) {
    return SerialiseString(*text, count);
  }
  return SerialiseString(text);
}

// TCS layout, from saga-pc editor/edlevelall.h
class EdOutputStream : public EdStream {
public:
  EdOutputStream() { mode = 2; }

  virtual ~EdOutputStream() {}

  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b200
i32 EdOutputStream::SerialiseString(char **text) {
  return SerialiseString(*text, 0);
}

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

extern "C" f32 NuFsqrt(f32 f);

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b3f0
f32 LineToPointDistance(VuVec &origin, VuVec &direction, VuVec &point,
                        VuVec *closest) {
  f32 length = NuFsqrt(direction.x * direction.x + direction.y * direction.y +
                       direction.z * direction.z);
  f32 inverse_length = 1.0f / length;
  VuVec normal;
  __declspec(align(16)) VuVec offset;
  f32 projection;
  f32 distance;
  normal.x = direction.x * inverse_length;
  normal.y = direction.y * inverse_length;
  normal.z = direction.z * inverse_length;
  offset.x = point.x - origin.x;
  offset.y = point.y - origin.y;
  offset.z = point.z - origin.z;
  projection = offset.x * normal.x + offset.y * normal.y + offset.z * normal.z;
  if (projection <= 0.0f) {
    normal.x = origin.x;
    normal.y = origin.y;
    normal.z = origin.z;
    normal.w = origin.w;
  } else {
    if (projection >= length) {
      offset.x = origin.x + direction.x;
      offset.y = origin.y + direction.y;
      offset.z = origin.z + direction.z;
    } else {
      normal.x *= projection;
      normal.y *= projection;
      normal.z *= projection;
      offset.x = origin.x + normal.x;
      offset.y = origin.y + normal.y;
      offset.z = origin.z + normal.z;
    }
    normal.x = offset.x;
    normal.y = offset.y;
    normal.z = offset.z;
    normal.w = offset.w;
  }
  offset.x = normal.x - point.x;
  offset.y = normal.y - point.y;
  offset.z = normal.z - point.z;
  distance =
      NuFsqrt(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
  if (closest != NULL) {
    closest->x = normal.x;
    closest->y = normal.y;
    closest->z = normal.z;
    closest->w = normal.w;
  }
  return distance;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b5f0
f32 LineToPlaneDistance(VuVec &origin, VuVec &direction, VuVec &plane) {
  __declspec(align(16)) VuVec end;
  f32 dot;
  f32 start_distance;
  f32 end_distance;
  end.x = origin.x + direction.x;
  end.y = direction.y + origin.y;
  end.z = direction.z + origin.z;
  dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
  start_distance = dot + plane.w;
  dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
  end_distance = dot + plane.w;
  if (start_distance < 0.0f && end_distance < 0.0f) {
    return start_distance > end_distance ? start_distance : end_distance;
  }
  if (start_distance > 0.0f && end_distance > 0.0f) {
    return start_distance < end_distance ? start_distance : end_distance;
  }
  return 0.0f;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b700
i32 LineToPlaneIntersecion(VuVec &origin, VuVec &direction, VuVec &plane,
                           VuVec *intersection) {
  __declspec(align(16)) VuVec end;
  f32 dot;
  f32 start_distance;
  f32 end_distance;
  end.x = origin.x + direction.x;
  end.y = origin.y + direction.y;
  end.z = origin.z + direction.z;
  dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
  start_distance = dot + plane.w;
  dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
  end_distance = dot + plane.w;
  if (start_distance * end_distance < 0.0) {
    if (intersection != NULL) {
      f32 t = -start_distance / (end_distance - start_distance);
      end.x = direction.x * t;
      end.y = direction.y * t;
      end.z = direction.z * t;
      intersection->x = end.x;
      intersection->y = end.y;
      intersection->z = end.z;
      intersection->w = end.w;
      intersection->x += origin.x;
      intersection->y += origin.y;
      intersection->z += origin.z;
    }
    return 1;
  }
  return 0;
}

// TCS layout, from saga-pc editor/edlevelall.h
struct EdString { // size 0x4
  char *data;     // 0x0

  EdString() : data(NULL) {}

  void Set(const char *value);
  ~EdString();
  i32 RoundedCapacity(i32 size);
  char *GetText();
};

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
// FUNCTION: LEGOBATMAN 0x0079c930
void Placeable::SetParams(const char *value) { params.Set(value); }

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079d240
void SerialiseChar(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 1, 1);
}
