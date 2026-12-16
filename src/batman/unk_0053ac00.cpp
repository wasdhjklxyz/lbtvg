// batman/, file unknown (between pcbatman.cpp and pcapi.cpp by link order):
// OggReader (RTTI .?AVOggReader@@, vtable 0x867604), a WavReader that
// decodes through vorbisfile when the 0x40 flag is set, 0x53ab10..0x53b340.

#include "../nu2api/nucore/common.h"
// windows.h
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <string.h>
#include <windows.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0053ab10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct nudathdr_s;
struct WRFORMAT_s;

// Slots from the WavReader vtable 0x8675cc (src/batman/unk_0053a4b0.cpp).
class WavReader {
public:
  WavReader();
  virtual ~WavReader();
  virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Close();
  virtual void *GetFormat();
  virtual u32 GetSize();
  virtual HRESULT ResetFile();
  virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
  virtual i32 SetOffset(f32 offset);

  u8 pad04[0x18 - 4];
  unsigned char primary[0x40 - 0x18]; // 0x18, the WAVEFORMATEX
};

struct OggVorbis_File;

struct OGGMEM_s {
  u8 pad0[0x104];
  u8 *data; // 0x104
  u32 size; // 0x108
  u32 time; // 0x10c
};

i32 ov_clear(OggVorbis_File *vf);
i32 ov_raw_seek(OggVorbis_File *vf, __int64 pos);
__int64 ov_pcm_total(OggVorbis_File *vf, i32 i);
i32 ov_time_seek(OggVorbis_File *vf, double pos);
__int64 ov_pcm_tell(OggVorbis_File *vf);
i32 ov_read(OggVorbis_File *vf, char *buffer, i32 length, i32 bigendianp,
            i32 word, i32 sgned, i32 *bitstream);
extern "C" unsigned int NuTimeGetTime(void);
void NuMemCpy(void *dst, const void *src, u32 size);
extern "C" i32 NuThreadCreateCriticalSection(void);
extern "C" void NuThreadDestroyCriticalSection(i32 cs);

// GLOBAL: LEGOBATMAN 0x009e8178
extern i32 g_unk009e8178; // OggReader critical section
// GLOBAL: LEGOBATMAN 0x009e7c28
extern u8 g_unk009e7c28[0x550];

class OggReader : public WavReader {
public:
  OggReader();
  virtual ~OggReader();
  virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Close();
  virtual void *GetFormat();
  virtual u32 GetSize();
  virtual HRESULT ResetFile();
  virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
  virtual i32 SetOffset(f32 offset);

  unsigned char flag; // 0x40, 1 = ogg
  u8 pad41[0x48 - 0x41];
  u8 vf[0x318 - 0x48];          // 0x48, OggVorbis_File
  OGGMEM_s *mem;                // 0x318, the in-memory .ogg being decoded
  u32 mem_pos;                  // 0x31c
  unsigned char alternate[0xc]; // 0x320, the decoded WAVEFORMATEX
  u16 block_align;              // 0x32c
};

// FUNCTION: LEGOBATMAN 0x0053ab50
OggReader::OggReader() {
  flag = 0;
  mem = 0;
  mem_pos = 0;
  if (g_unk009e8178 == 0)
    g_unk009e8178 = NuThreadCreateCriticalSection();
  memset(g_unk009e7c28, 0, sizeof(g_unk009e7c28));
}

// FUNCTION: LEGOBATMAN 0x0053abb0
HRESULT OggReader::Open(char *name, WAVEFORMATEX *wfx) { return E_FAIL; }

// FUNCTION: LEGOBATMAN 0x0053abc0
u32 OggReader::GetSize() {
  if (!flag)
    return WavReader::GetSize();
  if (mem != 0)
    return (u32)ov_pcm_total((OggVorbis_File *)vf, -1) * block_align;
  return 0;
}

// "default, then override" keeps the original's branch order; an early
// return swaps the two leas and does not match.
// FUNCTION: LEGOBATMAN 0x0053ac00
void *OggReader::GetFormat() {
  void *result = primary;
  if (flag)
    result = alternate;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0053ac10
HRESULT OggReader::ResetFile() {
  if (!flag)
    return WavReader::ResetFile();
  if (mem != 0)
    return ov_raw_seek((OggVorbis_File *)vf, 0) < 0 ? E_FAIL : S_OK;
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053ac50
HRESULT OggReader::Read(u8 *buf, u32 size, u32 *read) {
  if (!flag)
    return WavReader::Read(buf, size, read);
  if (mem == 0) {
    *read = 0;
    return E_FAIL;
  }
  NuTimeGetTime();
  i32 bitstream = 0;
  i32 r = ov_read((OggVorbis_File *)vf, (char *)buf, size, 0, 2, 1, &bitstream);
  if (r < 0) {
    if (read != 0)
      *read = 0;
    return E_FAIL;
  }
  buf += r;
  u32 total = r;
  while (r > 0 && total < size) {
    r = ov_read((OggVorbis_File *)vf, (char *)buf, size - total, 0, 2, 1,
                &bitstream);
    if (r < 0) {
      if (read != 0)
        *read = 0;
      return E_FAIL;
    }
    total += r;
    buf += r;
  }
  if (total < size)
    memset(buf, 0, size - total);
  if (read != 0)
    *read = total;
  return S_OK;
}

// FUNCTION: LEGOBATMAN 0x0053ad60
HRESULT OggReader::Close() {
  if (!flag)
    return WavReader::Close();
  if (mem == 0)
    return E_FAIL;
  ov_clear((OggVorbis_File *)vf);
  mem = 0;
  return S_OK;
}

// FUNCTION: LEGOBATMAN 0x0053ada0
i32 OggReader::SetOffset(f32 offset) {
  if (!flag)
    return WavReader::SetOffset(offset);
  if (mem == 0)
    return -1;
  ov_time_seek((OggVorbis_File *)vf, offset);
  return (i32)ov_pcm_tell((OggVorbis_File *)vf) * block_align;
}

// STUB: LEGOBATMAN 0x0053ae00
// register allocation differs (orig keeps the data pointer in ebp)
u32 ovcb_read(void *ptr, u32 size, u32 nmemb, void *datasource) {
  OggReader *reader = (OggReader *)datasource;
  u8 *data;
  if (reader->mem != 0 && (data = reader->mem->data) != 0) {
    u32 avail = reader->mem->size - reader->mem_pos;
    u32 bytes = size * nmemb;
    if (bytes >= avail)
      bytes = avail;
    NuMemCpy(ptr, data + reader->mem_pos, bytes);
    reader->mem_pos += bytes;
    return bytes / size;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0053ae70
// SEEK_END: orig adds size + pos then offset; ours adds offset first
i32 ovcb_seek(void *datasource, __int64 offset, i32 whence) {
  OggReader *reader = (OggReader *)datasource;
  if (reader->mem != 0) {
    if (whence == 0)
      return reader->mem_pos = (u32)offset;
    if (whence == 1) {
      u32 pos = reader->mem_pos + (u32)offset;
      reader->mem_pos = pos;
      return pos;
    }
    if (whence == 2) {
      u32 pos = reader->mem->size + reader->mem_pos + (u32)offset;
      reader->mem_pos = pos;
      return pos;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0053aed0
i32 ovcb_close(void *datasource) {
  ((OggReader *)datasource)->mem = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0053aef0
i32 ovcb_tell(void *datasource) {
  OggReader *reader = (OggReader *)datasource;
  if (reader->mem == 0)
    return 0;
  return reader->mem_pos;
}

// FUNCTION: LEGOBATMAN 0x0053af10
OggReader::~OggReader() {
  if (flag && g_unk009e8178 != 0) {
    NuThreadDestroyCriticalSection(g_unk009e8178);
    g_unk009e8178 = 0;
  }
  Close();
}

struct ov_callbacks_s {
  void *read_func;
  void *seek_func;
  void *close_func;
  void *tell_func;
};
int ov_open_callbacks(void *f, OggVorbis_File *vf, char *initial, long ibytes,
                      ov_callbacks_s callbacks);
extern "C" void NuThreadCriticalSectionBegin(i32 cs);
extern "C" void NuThreadCriticalSectionEnd(i32 cs);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *p, const char *file, int line);
struct vorbis_info_s {
  i32 version;
  i32 channels;
  i32 rate;
};
vorbis_info_s *ov_info(OggVorbis_File *vf, int link);
u32 ovcb_read(void *ptr, u32 size, u32 nmemb, void *datasource);
i32 ovcb_seek(void *datasource, __int64 offset, i32 whence);
i32 ovcb_close(void *datasource);
i32 ovcb_tell(void *datasource);

// FUNCTION: LEGOBATMAN 0x0053afc0
HRESULT OggReader::Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx) {
  NuTimeGetTime();
  if (NuStrIStr(name, ".ogg") == 0) {
    flag = 0;
    return WavReader::Open(hdr, name, wfx);
  }
  NuThreadCriticalSectionBegin(g_unk009e8178);
  flag = 1;
  mem = 0;
  OGGMEM_s *tbl = (OGGMEM_s *)g_unk009e7c28;
  {
    i32 i = 0;
    char *p = (char *)g_unk009e7c28;
    do {
      if (NuStrICmp(p, name) == 0) {
        mem = (OGGMEM_s *)(g_unk009e7c28 + i * 0x110);
        break;
      }
      p += 0x110;
      i++;
    } while (p != (char *)&g_unk009e8178);
  }
  if (mem == 0) {
    i32 best = 0;
    i32 i = 0;
    i32 boff = 0;
    i32 off = 0;
    do {
      OGGMEM_s *e = (OGGMEM_s *)(g_unk009e7c28 + off);
      OGGMEM_s *b = (OGGMEM_s *)(g_unk009e7c28 + boff);
      if (e->size == 0 || (i32)e->time < (i32)b->time) {
        best = i;
        boff = off;
      }
      off += 0x110;
      i++;
    } while (off != 0x550);
    mem = &tbl[best];
    if (mem->data != 0) {
      NuMemFreeFn(mem->data, ".\\pc\\oggreader.cpp", 0x68);
      mem->data = 0;
    }
    HANDLE h = CreateFileA(name, 0x80000000, 1, 0, 3, 0x8000001, 0);
    if (h == INVALID_HANDLE_VALUE) {
      mem = 0;
      NuThreadCriticalSectionEnd(g_unk009e8178);
      return E_FAIL;
    }
    mem->size = GetFileSize(h, 0);
    if ((i32)mem->size <= 0) {
      mem = 0;
      CloseHandle(h);
      NuThreadCriticalSectionEnd(g_unk009e8178);
      return E_FAIL;
    }
    mem->data = (u8 *)NuMemAllocFn(mem->size, ".\\pc\\oggreader.cpp", 0x85);
    mem_pos = 0;
    if (mem->data == 0) {
      mem = 0;
      CloseHandle(h);
      NuThreadCriticalSectionEnd(g_unk009e8178);
      return E_FAIL;
    }
    mem->time = NuTimeGetTime();
    NuStrCpy((char *)mem, name);
    DWORD got = 0;
    ReadFile(h, mem->data, mem->size, &got, 0);
    CloseHandle(h);
  } else {
    mem_pos = 0;
    mem->time = NuTimeGetTime();
  }
  NuTimeGetTime();
  ov_callbacks_s cb = {(void *)ovcb_read, (void *)ovcb_seek, (void *)ovcb_close,
                       (void *)ovcb_tell};
  if (ov_open_callbacks(this, (OggVorbis_File *)vf, 0, 0, cb) < 0) {
    mem = 0;
    NuThreadCriticalSectionEnd(g_unk009e8178);
    return E_FAIL;
  }
  vorbis_info_s *info = ov_info((OggVorbis_File *)vf, 0);
  WAVEFORMATEX *w = (WAVEFORMATEX *)alternate;
  w->wFormatTag = 1;
  w->nChannels = (WORD)info->channels;
  w->nSamplesPerSec = info->rate;
  w->nAvgBytesPerSec = (info->rate * info->channels * 16) / 8;
  i32 ba = (info->channels * 16) / 8;
  w->wBitsPerSample = 16;
  w->cbSize = 0;
  w->nBlockAlign = (WORD)ba;
  *wfx = *w;
  NuThreadCriticalSectionEnd(g_unk009e8178);
  return S_OK;
}

// SYNTHETIC: LEGOBATMAN 0x0053b2f0 OggReader::`scalar deleting destructor'

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0053ac00(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
