#pragma once

#include "../../nu2api/nucore/common.h"
#include <string.h>

struct VuMtx;
struct VuVec;
union variptr_u;
typedef union variptr_u VARIPTR;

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

struct EdString { // size 0x4
  char *data;     // 0x0

  EdString() : data(NULL) {}

  void Set(const char *value);
  ~EdString();
  i32 RoundedCapacity(i32 size);
  char *GetText();
};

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
