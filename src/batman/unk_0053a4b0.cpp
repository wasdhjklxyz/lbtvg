// batman/, file unknown: WavReader (RTTI .?AVWavReader@@, vtable 0x8675cc),
// 0x53a4b0..0x53aaf4. Slots: deleting dtor, Open(nudathdr_s*, ...),
// Open(char*, ...), Close, GetFormat, GetSize, ResetFile, Read, SetOffset.

#include "../nu2api/nucore/common.h"
#include <string.h>
// windows.h
#include "../nu2api/numath/nuinline_unk.h"
#include <windows.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00539220
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Raw view of the dat header: only the archive file name is evidenced.
struct nudathdr_s {
  u8 pad00[0xbc];
  char *file_name; // 0xbc
};

// Looks a file up in the dat; returns its offset and size.
i32 Unk006ddac0(nudathdr_s *hdr, char *name, LARGE_INTEGER *offset, u32 *size);

// Raw view of the WAVEFORMATEX at 0x18.
struct WRFORMAT_s {
  u16 format_tag;        // 0x18
  u16 channels;          // 0x1a
  u32 samples_per_sec;   // 0x1c
  u32 avg_bytes_per_sec; // 0x20
  u16 block_align;       // 0x24
  u16 bits_per_sample;   // 0x26
  u16 cb_size;           // 0x28
};

// The 8-byte base at 0x10 does not pad the vfptr: 4-byte packing.
#pragma pack(push, 4)
class WavReader {
public:
  WavReader();
  virtual ~WavReader();
  virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Close();
  virtual WRFORMAT_s *GetFormat();
  virtual u32 GetSize();
  virtual HRESULT ResetFile();
  virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
  virtual i32 SetOffset(f32 offset);

  struct CHUNKINFO {
    u32 id;     // 0x00
    u32 size;   // 0x04
    u32 offset; // 0x08, data start relative to base
  };

  u32 MakeFourCC(char *s);
  BOOL FindChunk(HANDLE file, char *id, CHUNKINFO *ck);
  BOOL LeaveChunk(HANDLE file, CHUNKINFO *ck);
  BOOL SetFilePointer64(HANDLE file, LONGLONG distance, LONGLONG *new_pos,
                        DWORD method);

  u32 u04;     // 0x04
  HANDLE file; // 0x08
  u8 pad0c[0x10 - 0xc];
  LARGE_INTEGER base; // 0x10, start of the wave data in the file
  WRFORMAT_s format;  // 0x18
  i32 data_start;     // 0x2c
  i32 data_end;       // 0x30
  i32 position;       // 0x34
  i32 data_offset;    // 0x38
  u32 data_size;      // 0x3c
};
#pragma pack(pop)

extern void(__stdcall *g_unk02a17bfc)(void *);

struct Ptr64Holder {
  char pad0[0x64];
  void *p;
  void Release();
};

extern void(__stdcall *g_unk02a17934)(void *);
extern void(__stdcall *g_unk02a17938)(void *);

struct Unk539a10Sub {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void __stdcall v18();
};

struct Unk539a10Obj {
  void(__stdcall **vtbl)(void *);
};

struct Unk539a10 {
  char pad0[8];
  i32 mode;
  char pad0c[0x54 - 0xc];
  Unk539a10Sub *sub;
  char pad58[0x88 - 0x58];
  char lock88[0x18];
  char locka0[0x3f4 - 0xa0];
  i32 flag3f4;
  void Unlock();
};

struct Unk539990 {
  char pad0[8];
  i32 mode;
  char pad0c[0x1b8 - 0xc];
  i32 f1b8;
  __declspec(noinline) int Check();
};

struct Unk539930Sub;
struct Unk539930SubVtbl {
  char pad[0x3c];
  void(__stdcall *slot3c)(Unk539930Sub *, i32);
};
struct Unk539930Sub {
  Unk539930SubVtbl *vtbl;
};
struct Unk539930 {
  char pad0[0x10];
  volatile i32 f10;
  volatile i32 f14;
  char pad18[0x54 - 0x18];
  Unk539930Sub *sub;
  char pad58[0xa0 - 0x58];
  char cs[1];
  int SetValue(i32 v);
};

struct Unk539480 {
  char pad0[0x70];
  char cs[0x48];
  i32 items[0x40];
  i32 count;
  bool Contains(i32 v);
};

struct Unk539420 {
  char pad0[0x70];
  char cs[0x48];
  i32 items[0x20];
  i32 extra[0x20];
  i32 count;
  i32 head;
  i32 Pop(i32 *out);
};

extern void(__stdcall *g_unk02a17950)(void *);

struct Unk5393a0 {
  char pad0[0x60];
  void *event;
  char pad64[0x70 - 0x64];
  char cs[0x48];
  i32 items[0x20];
  i32 extra[0x20];
  i32 count;
  i32 head;
  i32 tail;
  i32 Push(i32 a, i32 b);
};

struct Unk539290Src {
  u16 tag;
  u16 channels;
  u32 samples_per_sec;
  u32 avg_bytes_per_sec;
  u16 block_align;
  u16 bits_per_sample;
};

struct Unk539290 {
  char pad0[0x10];
  i32 f10;
  i32 f14;
  char pad18[4];
  u16 tag1c;
  u16 channels;
  u32 samples_per_sec;
  u32 avg_bytes_per_sec;
  u16 block_align;
  u16 bits_per_sample;
  char pad2c[4];
  u32 desc_size;
  u32 desc_flags;
  u32 desc_bytes;
  u32 desc_reserved;
  void *desc_wfx;
  u32 desc_rest[4];
  void **buffer;
  i32 f58;
  char pad5c[0xa0 - 0x5c];
  char cs[1];
  char padA1[0x3fc - 0xa1];
  void **dsound;
  int Create(Unk539290Src *src);
};

extern char g_unk008a6ad4[];

// STUB: LEGOBATMAN 0x00539290
int Unk539290::Create(Unk539290Src *src) {
  if (buffer != NULL) {
    void **tmp;
    u32 *d;
    g_unk02a17938(cs);
    ((void(__stdcall *)(void *))(*(void ***)buffer)[2])(buffer);
    buffer = NULL;
    samples_per_sec = src->samples_per_sec;
    channels = src->channels;
    block_align = src->block_align;
    bits_per_sample = src->bits_per_sample;
    avg_bytes_per_sec = src->avg_bytes_per_sec;
    d = &desc_size;
    f58 = 4;
    d[1] = 0;
    d[2] = 0;
    d[3] = 0;
    d[4] = 0;
    d[5] = 0;
    d[6] = 0;
    d[7] = 0;
    d[8] = 0;
    desc_bytes = avg_bytes_per_sec * f58;
    d[0] = 0x24;
    desc_flags = 0x10080;
    desc_wfx = &tag1c;
    tmp = NULL;
    buffer = NULL;
    if (((int(__stdcall *)(void *, void *, void *, void *))(
            *(void ***)dsound)[3])(dsound, d, &tmp, NULL) >= 0) {
      if (((int(__stdcall *)(void *, void *, void *))(*(void ***)tmp)[0])(
              tmp, g_unk008a6ad4, &buffer) >= 0) {
        ((void(__stdcall *)(void *, void *))(*(void ***)buffer)[0xf])(
            buffer, (void *)f10);
        f14 = f10;
      }
      ((void(__stdcall *)(void *))(*(void ***)tmp)[2])(tmp);
    }
    g_unk02a17934(cs);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005393a0
i32 Unk5393a0::Push(i32 a, i32 b) {
  i32 r = 0;
  g_unk02a17938(cs);
  if (count < 0x20) {
    items[tail] = a;
    extra[tail] = b;
    r = 1;
    tail = (tail + 1) & 0x1f;
    count++;
  }
  g_unk02a17934(cs);
  if (r) {
    g_unk02a17950(event);
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00539420
i32 Unk539420::Pop(i32 *out) {
  i32 r = 0;
  g_unk02a17938(cs);
  if (count > 0) {
    r = items[head];
    if (out != NULL) {
      *out = extra[head];
    }
    head = (head + 1) & 0x1f;
    count += -1;
  }
  g_unk02a17934(cs);
  return r;
}

// FUNCTION: LEGOBATMAN 0x00539480
bool Unk539480::Contains(i32 v) {
  bool found = false;
  g_unk02a17938(cs);
  for (i32 i = 0; i != count; i++) {
    if (items[i] == v) {
      found = true;
      break;
    }
  }
  g_unk02a17934(cs);
  return found;
}

struct Unk5398d0 : Unk5393a0 {
  i32 Fn();
};

i32 NuStrNCpy(char *dst, const char *src, i32 n);

struct Unk539860 : Unk5393a0 {
  char pad1c4[0x1e0 - 0x1c4];
  char name[0x104];
  char pad2e4[0x3ec - 0x2e4];
  f32 value;
  i32 Fn(const char *s, f32 v);
};

// FUNCTION: LEGOBATMAN 0x00539860
i32 Unk539860::Fn(const char *s, f32 v) {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  NuStrNCpy(name, s, 0x104);
  value = v;
  return Push(1, 0);
}

// FUNCTION: LEGOBATMAN 0x005398d0
i32 Unk5398d0::Fn() {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(3, 0);
}

struct Unk5398f0 : Unk5393a0 {
  i32 Fn();
};

// FUNCTION: LEGOBATMAN 0x005398f0
i32 Unk5398f0::Fn() {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(4, 0);
}

struct Unk539910 : Unk5393a0 {
  i32 Fn();
};

// FUNCTION: LEGOBATMAN 0x00539910
i32 Unk539910::Fn() {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(5, 0);
}

struct Unk5398b0 : Unk5393a0 {
  i32 Fn(i32 b);
};

// FUNCTION: LEGOBATMAN 0x005398b0
i32 Unk5398b0::Fn(i32 b) {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(2, b);
}

// FUNCTION: LEGOBATMAN 0x00539930
int Unk539930::SetValue(i32 v) {
  if (this == NULL) {
    return 0;
  }
  f14;
  g_unk02a17938(cs);
  Unk539930Sub *s = sub;
  f10 = v;
  if (s != NULL) {
    s->vtbl->slot3c(sub, f10);
    f14 = f10;
  }
  g_unk02a17934(cs);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00539990
int Unk539990::Check() {
  if (this == NULL)
    return 1;
  if (f1b8 == 0) {
    volatile i32 *pm = &mode;
    if (*pm == 0)
      return 1;
    if (*pm == 3)
      return 1;
  }
  return 0;
}

struct Unk5399c0 {
  char pad0[8];
  i32 mode;
  i32 f0c;
  int Calc();
};

// FUNCTION: LEGOBATMAN 0x005399c0
int Unk5399c0::Calc() {
  if (this == NULL)
    return 0;
  if (((Unk539480 *)this)->Contains(3))
    return 2;
  volatile i32 *pm = &mode;
  if (*pm == 2 || (*pm == 3 && f0c != 0))
    return 1;
  return ((Unk539990 *)this)->Check() ? 0 : 2;
}

// STUB: LEGOBATMAN 0x00539a10
void Unk539a10::Unlock() {
  if (this != NULL) {
    void(__stdcall * enter)(void *) = g_unk02a17938;
    enter(lock88);
    char *l = locka0;
    enter(l);
    i32 m = mode;
    if (m == 2 && sub != NULL) {
      ((Unk539a10Obj *)sub)->vtbl[0x12](sub);
    }
    g_unk02a17934(l);
    flag3f4 = 1;
  }
}

extern void *(__stdcall *g_unk02a17c00)(i32, i32, void *, i32, i32);

struct Unk539ac0 {
  char pad0[0x5c];
  void *f5c;
  char pad60[4];
  void *p;
  void Create();
};

struct Unk539a60Obj;
struct Unk539a60Vtbl {
  char pad[0x30];
  void(__stdcall *slot30)(Unk539a60Obj *, i32, i32, i32);
};
struct Unk539a60Obj {
  Unk539a60Vtbl *vtbl;
};
struct Unk539a60 {
  char pad0[8];
  i32 mode;
  char pad0c[0x54 - 0xc];
  Unk539a60Obj *sub;
  char pad58[0x88 - 0x58];
  char lock88[0x18];
  char locka0[0x3f4 - 0xa0];
  i32 flag3f4;
  void Release();
};

// STUB: LEGOBATMAN 0x00539a60
void Unk539a60::Release() {
  if (this != NULL && flag3f4 != 0) {
    g_unk02a17938(locka0);
    i32 m = mode;
    if (m == 2 && sub != NULL) {
      sub->vtbl->slot30(sub, 0, 0, 1);
    }
    void(__stdcall * leave)(void *) = g_unk02a17934;
    leave(locka0);
    flag3f4 = 0;
    leave(lock88);
  }
}

// FUNCTION: LEGOBATMAN 0x00539ac0
void Unk539ac0::Create() {
  if (p) {
    g_unk02a17bfc(p);
  }
  p = g_unk02a17c00(0x1f4, 0x64, f5c, 0, 0x21);
}

// FUNCTION: LEGOBATMAN 0x00539af0
void Ptr64Holder::Release() {
  if (p)
    g_unk02a17bfc(p);
  p = 0;
}

extern void(__stdcall *g_unk02a1790c)(i32);
extern void(__stdcall *g_unk02a17958)(void *);
extern void(__stdcall *g_unk02a17954)(i32);
struct Unk539b10Obj;
struct Unk539b10Vtbl {
  void *pad0;
  void *pad4;
  void(__stdcall *slot8)(Unk539b10Obj *);
};
struct Unk539b10Obj {
  Unk539b10Vtbl *vtbl;
};
struct Unk539b10Del {
  virtual ~Unk539b10Del();
};
struct Unk539b10 {
  i32 state;
  char pad4[0x54 - 4];
  Unk539b10Obj *obj54;
  i32 f58;
  i32 h5c;
  i32 h60;
  void *p64;
  i32 f68;
  char pad6c[4];
  char lock70[0x18];
  char lock88[0x18];
  char locka0[0x1dc - 0xa0];
  Unk539b10Del *p1dc;
  char pad1e0[0x3f4 - 0x1e0];
  i32 flag3f4;
  void Shutdown();
};

// FUNCTION: LEGOBATMAN 0x00539b10
void Unk539b10::Shutdown() {
  if (this != NULL) {
    if (state != 0) {
      if (flag3f4 != 0) {
        ((Unk539a60 *)this)->Release();
      }
      if (state != 0) {
        ((Unk5393a0 *)this)->Push(3, 0);
      }
      ((Unk5393a0 *)this)->Push(6, 0);
      if (f68 != 0) {
        void(__stdcall * sleep)(i32) = g_unk02a1790c;
        do {
          sleep(10);
        } while (f68 != 0);
      }
    }
    if (p1dc != NULL) {
      delete p1dc;
    }
    void(__stdcall * del)(void *) = g_unk02a17958;
    p1dc = NULL;
    del(locka0);
    del(lock88);
    del(lock70);
    void(__stdcall * close)(i32) = g_unk02a17954;
    if (h60 != -1) {
      close(h60);
    }
    if (h5c != -1) {
      close(h5c);
    }
    void *t = p64;
    h60 = -1;
    h5c = -1;
    if (t != NULL) {
      g_unk02a17bfc(t);
    }
    Unk539b10Obj *o = obj54;
    p64 = NULL;
    if (o != NULL) {
      o->vtbl->slot8(o);
    }
    obj54 = NULL;
    state = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0053a480
// Debug report, compiled out.
static void WavDebugUnk0053a480(...) {}

// FUNCTION: LEGOBATMAN 0x0053a4b0
WavReader::WavReader() { file = 0; }

// FUNCTION: LEGOBATMAN 0x0053a4c0
HRESULT WavReader::Open(char *name, WAVEFORMATEX *wfx) { return E_FAIL; }

// FUNCTION: LEGOBATMAN 0x0053a4d0
WRFORMAT_s *WavReader::GetFormat() { return &format; }

// FUNCTION: LEGOBATMAN 0x0053a4e0
u32 WavReader::MakeFourCC(char *s) {
  return ((((s[3] << 8) | s[2]) << 8 | s[1]) << 8) | s[0];
}

// FUNCTION: LEGOBATMAN 0x0053a510
u32 WavReader::GetSize() {
  if (file != 0)
    return (data_end - data_start) * format.block_align;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0053a530
HRESULT WavReader::ResetFile() {
  if (file != 0) {
    position = data_start;
    return S_OK;
  }
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053a550
HRESULT WavReader::Close() {
  if (file != 0) {
    CloseHandle(file);
    file = 0;
    return S_OK;
  }
  return E_FAIL;
}

// STUB: LEGOBATMAN 0x0053a580
// clamp result lands in eax instead of ecx (4 MIN/MAX spellings tried)
i32 WavReader::SetOffset(f32 offset) {
  u32 align = format.block_align;
  position = (i32)((f32)(format.avg_bytes_per_sec / align) * offset);
  position = MAX(data_start, MIN(data_end, position));
  return align * position;
}

// FUNCTION: LEGOBATMAN 0x0053a5f0
BOOL WavReader::SetFilePointer64(HANDLE file, LONGLONG distance,
                                 LONGLONG *new_pos, DWORD method) {
  LARGE_INTEGER dist;
  LARGE_INTEGER pos;
  dist.QuadPart = distance;
  BOOL ok = SetFilePointerEx(file, dist, &pos, method);
  if (new_pos != 0)
    *new_pos = pos.QuadPart;
  return ok;
}

// FUNCTION: LEGOBATMAN 0x0053a630
WavReader::~WavReader() {
  if (file != 0) {
    CloseHandle(file);
    file = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0053a650
BOOL WavReader::FindChunk(HANDLE file, char *id, CHUNKINFO *ck) {
  u32 fourcc = MakeFourCC(id);
  DWORD read;
  LARGE_INTEGER pos;
  LARGE_INTEGER dist;
  while (ReadFile(file, ck, 8, &read, NULL) && read == 8) {
    if (ck->id == fourcc) {
      dist.QuadPart = 0;
      SetFilePointerEx(file, dist, &pos, FILE_CURRENT);
      ck->offset = pos.LowPart - base.LowPart;
      return TRUE;
    }
    dist.QuadPart = ck->size;
    if (SetFilePointerEx(file, dist, &pos, FILE_CURRENT) == -1)
      break;
  }
  return FALSE;
}

// FUNCTION: LEGOBATMAN 0x0053a710
BOOL WavReader::LeaveChunk(HANDLE file, CHUNKINFO *ck) {
  LARGE_INTEGER pos;
  LARGE_INTEGER dist;
  dist.QuadPart = (LONGLONG)ck->offset + ck->size + base.QuadPart;
  return SetFilePointerEx(file, dist, &pos, FILE_BEGIN) != -1;
}

// FUNCTION: LEGOBATMAN 0x0053a760
HRESULT WavReader::Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx) {
  struct {
    u32 riff;
    u32 size;
    u32 wave;
  } riff;
  DWORD read;
  CHUNKINFO ck;
  file = 0;
  base.QuadPart = 0;
  if (hdr != NULL) {
    u32 size;
    if (Unk006ddac0(hdr, name, &base, &size)) {
      WavDebugUnk0053a480(name);
      file = CreateFileA(hdr->file_name, GENERIC_READ, FILE_SHARE_READ, NULL,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
      if (file != INVALID_HANDLE_VALUE)
        SetFilePointer64(file, base.QuadPart, NULL, FILE_BEGIN);
      else {
        WavDebugUnk0053a480(hdr->file_name);
      }
    }
  } else {
    WavDebugUnk0053a480(name);
    file =
        CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                    FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_READONLY, NULL);
  }
  if (file != INVALID_HANDLE_VALUE) {
    if (ReadFile(file, &riff, 12, &read, NULL) && read == 12 &&
        riff.riff == 0x46464952 && riff.wave == 0x45564157 &&
        FindChunk(file, "fmt ", &ck) && ck.size >= 16) {
      memset(&format, 0, sizeof(WAVEFORMATEX));
      if (ReadFile(file, &format, 16, &read, NULL) && read == 16) {
        format.cb_size = 0;
        if (wfx != NULL)
          *wfx = *(WAVEFORMATEX *)&format;
        if (format.format_tag == 1) {
          LeaveChunk(file, &ck);
          if (FindChunk(file, "data", &ck)) {
            data_offset = ck.offset;
            data_size = ck.size;
            if (ck.size != 0) {
              data_end = (i32)ck.size / format.block_align - 1;
              data_start = 0;
              position = 0;
              return S_OK;
            }
          }
        }
      }
    }
    CloseHandle(file);
    file = 0;
    return E_FAIL;
  }
  WavDebugUnk0053a480(name);
  return E_FAIL;
}

// STUB: LEGOBATMAN 0x0053a990
// size/bytes/blocks land in ebx/edi/ebp instead of edi/ebx/ebp, frame 4 short
HRESULT WavReader::Read(u8 *buf, u32 size, u32 *read) {
  if (file != 0) {
    u32 align = format.block_align;
    i32 blocks = size / align;
    if (blocks >= data_end - position)
      blocks = data_end - position;
    u32 bytes = align * blocks;
    i32 offset = position * align;
    if (bytes != size) {
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(size, bytes);
    }
    LARGE_INTEGER dist;
    LARGE_INTEGER pos;
    dist.QuadPart = offset + base.QuadPart + data_offset;
    if (SetFilePointerEx(file, dist, &pos, FILE_BEGIN)) {
      DWORD got;
      if (ReadFile(file, buf, bytes, &got, NULL) && bytes == got) {
        if (read != 0)
          *read = got;
        position += blocks;
        return S_OK;
      }
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(bytes);
      WavDebugUnk0053a480(got);
      WavDebugUnk0053a480(size);
    } else {
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(offset);
      WavDebugUnk0053a480(data_offset);
      WavDebugUnk0053a480(GetSize());
    }
  }
  if (read != 0)
    *read = 0;
  return E_FAIL;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0053a4b0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// SYNTHETIC: LEGOBATMAN 0x0053aac0 WavReader::`scalar deleting destructor'
