// batman/, file unknown: DynamicMaterialManager and HiresTextureManager
// (Mac: StringToHash, IsDynamicMaterial, GetMaterial_Internal, IsLoaded,
// GetTexture_Internal, DumpLevel), 0x67a810..0x67abc8.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <new>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0067a7f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct WORLDINFO_s;
struct numtl_s {
  short pad0 : 4;
  short plane : 8;
  u8 pad2[0x40 - 2];
  u32 f40;
  u8 pad44[0x54 - 0x44];
  f32 r, g, b;
  u8 pad60[0x74 - 0x60];
  u16 tid;
};

// Raw view of the WORLDINFO_s level buffer (0x104).
struct HTWORLD_s {
  u8 pad0[0x104];
  variptr_u buf;     // 0x104
  variptr_u buf_end; // 0x108
};

i32 NuTexRead(char *name, variptr_u *buf, variptr_u buf_end);
void NuTexDestroy(i32 tid);

class DynamicMaterialManager {
public:
  static u32 StringToHash(char const *str);
  static i32 IsDynamicMaterial(numtl_s *mtl);
  numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;

  numtl_s *mtls[0x20]; // 0x000
  u32 b[0x40];         // 0x080
  u32 c[0x40];         // 0x180
};

struct HiresTexture {
  HiresTexture() : tid(0), name(0) {}

  WORLDINFO_s *world; // 0x0
  i32 tid;            // 0x4
  char *name;         // 0x8
};

class HiresTextureManager {
public:
  i32 IsLoaded(char *name, WORLDINFO_s *world);
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
  static void DumpLevel(WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;

  HiresTexture *textures[0x10]; // 0x00
};

// FUNCTION: LEGOBATMAN 0x0067a810
u32 DynamicMaterialManager::StringToHash(char const *str) {
  u32 hash = 0x811c9dc5;
  while (*str != 0) {
    hash = (hash ^ *str) * 0x199933;
    str++;
  }
  return hash;
}

// FUNCTION: LEGOBATMAN 0x0067a840
i32 DynamicMaterialManager::IsDynamicMaterial(numtl_s *mtl) {
  if (mtl != 0) {
    for (i32 i = 0; i < 0x20; i++) {
      if (m_oSingleton.mtls[i] == mtl)
        return 1;
    }
  }
  return 0;
}

numtl_s *NuMtlCreateEx3D(i32 count, i32 plane);
void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOBATMAN 0x0067a870
numtl_s *DynamicMaterialManager::GetMaterial(char const *a, char const *b,
                                             i32 plane) {
  u32 hash_b = 1;
  u32 hash_a = 1;
  if (a != 0 && b != 0) {
    hash_b = StringToHash(b);
    hash_a = StringToHash(a);
  }
  i32 free_slot = 0x20;
  for (i32 i = 0; i < 0x20; i++) {
    numtl_s *m = mtls[i];
    if (m == 0) {
      if (free_slot == 0x20)
        free_slot = i;
    } else if (m->plane == plane) {
      for (i32 j = 0; j < 2; j++) {
        if (c[i * 2 + j] == hash_b && this->b[i * 2 + j] == hash_a)
          return mtls[i];
      }
      if (c[i * 2] != 1 && hash_b != 1 && c[i * 2] != hash_b &&
          c[i * 2 + 1] <= 0) {
        c[i * 2 + 1] = hash_b;
        this->b[i * 2 + 1] = hash_a;
        return mtls[i];
      }
    }
  }
  if (free_slot >= 0x20)
    return 0;
  numtl_s *m = NuMtlCreateEx3D(1, plane);
  mtls[free_slot] = m;
  mtls[free_slot]->r = 0.0f;
  mtls[free_slot]->g = 0.0f;
  mtls[free_slot]->b = 0.0f;
  mtls[free_slot]->f40 &= 0xffff3fff;
  mtls[free_slot]->f40 = (mtls[free_slot]->f40 & 0xfffffff1) | 1;
  mtls[free_slot]->f40 = (mtls[free_slot]->f40 & 0xffffffef) | 0x20;
  mtls[free_slot]->tid = 0;
  NuMtlUpdate(mtls[free_slot]);
  c[free_slot * 2] = hash_b;
  this->b[free_slot * 2] = hash_a;
  return mtls[free_slot];
}

// FUNCTION: LEGOBATMAN 0x0067aa00
void Unk_0067aa00(void) {}

// FUNCTION: LEGOBATMAN 0x0067aa40
i32 HiresTextureManager::IsLoaded(char *name, WORLDINFO_s *world) {
  for (i32 i = 0; i < 0x10; i++) {
    HiresTexture *tex = textures[i];
    if (tex != 0 && tex->world == world && tex->tid > 0 &&
        NuStrICmp(tex->name, name) == 0)
      return tex->tid;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0067aaa0
void HiresTextureManager::DumpLevel(WORLDINFO_s *world) {
  for (i32 i = 0; i < 0x10; i++) {
    HiresTexture *tex = m_oSingleton.textures[i];
    if (tex != 0 && tex->world == world) {
      if (tex->tid != 0)
        NuTexDestroy(tex->tid);
      m_oSingleton.textures[i] = 0;
    }
  }
}

void NuSevereWarning(const char *fmt, ...);

// STUB: LEGOBATMAN 0x0067aae0
// ebx/edi swapped (orig keeps &world->buf in ebx, the slot index in edi);
// everything else matches.
i32 HiresTextureManager::GetTexture_Internal(char *name, WORLDINFO_s *world) {
  if (name == 0 || NuStrLen(name) == 0)
    return 0;
  i32 tid = IsLoaded(name, world);
  if (tid != 0)
    return tid;
  HTWORLD_s *w = (HTWORLD_s *)world;
  void *saved = w->buf.void_ptr;
  for (i32 i = 0; i < 0x10; i++) {
    if (textures[i] == 0) {
      w->buf.addr = (w->buf.addr + 0xf) & ~0xf;
      HiresTexture *tex = new (w->buf.void_ptr) HiresTexture;
      textures[i] = tex;
      w->buf.addr += sizeof(HiresTexture);
      tex->world = 0;
      tex->tid = 0;
      tex->name = "";
      tex->tid = NuTexRead(name, &w->buf, w->buf_end);
      if (tex->tid != 0) {
        tex->name = name;
        tex->world = world;
        return tex->tid;
      }
      w->buf.void_ptr = saved;
      textures[i] = 0;
      return 0;
    }
  }
  NuSevereWarning(name);
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0067a810(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
