// nu2api/nu3d/numtl_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nucore/common.h"
#include "../numath/nutrig_unk.h"
#include <string.h>

typedef struct numtl_s {
  unsigned char pad0[0x1d0];
  // NUSHADERMTLDESC shader is at 0xb4 (saga-pc nu2api/nu3d/numtl.h);
  // animation_offsets sits at 0x11c inside it.
  f32 animation_offsets[4][2]; // 0x1d0
  unsigned char pad1[0x2c0 - 0x1f0];
  u16 version; // 0x2c0, bumped by NuMtlUpdate
  u16 filler5;
} NUMTL;

void NuMtlUpdatePS(NUMTL *mtl);

#if 0
typedef int32_t i32;
typedef i32 NUCOLOUR32;

struct nushaderobject_s {
    NUSHADEROBJECTGLSL glsl;
    NUSHADERUSAGEMASK *usage_mask;
    i32 last_uniform_frame;   // 0x20
    void *last_light_packet;  // 0x24
    void *last_camera_packet; // 0x28
    GLSLParameter parameters[NUSHADEROBJECT_PARAMETERS_COUNT];
    // Present in both serialized objects and the original manager slot stride.
    u8 unknown_0x304[4];
};
typedef nushaderobject_s NUSHADEROBJECT;

struct nushaderobjectglsl_s {
    NUSHADEROBJECTBASE base;
    GLuint program;
    GLuint vertex_shader;
    GLuint fragment_shader;
};
typedef struct nushaderobjectglsl_s NUSHADEROBJECTGLSL;

struct GLSLParameter {
    i16 location;
    union {
        u8 element_count_and_setter;
        struct {
            u8 setter_class : 2;
            u8 element_count : 6;
        };
    };
    u8 array_size;
    u8 semantic;
    union {
        u8 type_and_flags;
        struct {
            u8 parameter_type : 4;
            u8 flags : 4;
        };
    };
    u8 reserved[2];

#ifdef __cplusplus
    void setElementsMatrix(i32 first_element, i32 count, const f32 *values) __attribute__((weak));
#endif
};

typedef struct nushadermtldesc_s {
    u32 flags; // 0x000

    i32 diffuse_map_tex_id[4];   // 0x004
    NUCOLOUR32 diffuse_color[4]; // 0x014

    f32 unknown_24;         // 0x024
    u8 unknown_28[0x0c];    // 0x028..0x033
    i32 lightmap_tex_id[2]; // 0x034
    u8 unknown_3c[0x08];    // 0x03C..0x043

    u8 blend_op2;  // 0x044 (0xff = no shader retrieval)
    u8 blend_op3;  // 0x045
    u8 blend_op4;  // 0x046
    u8 unknown_47; // 0x047

    i32 specular_map_tid;   // 0x048
    i32 normal_map_tid;     // 0x04C
    i32 envmap_cubic_tid;   // 0x050
    i32 shine_map_ps2_tid;  // 0x054
    i32 vtf_height_map_tid; // 0x058
    i32 vtf_normal_map_tid; // 0x05C

    u8 unknown_60[0x48]; // 0x060..0x0A7
    u8 unknown_a8;       // 0x0A8 (texture-count-ish, forced >= 1)
    u8 unknown_a9[0x63]; // 0x0A9..0x10B

    i32 tex_anim_data[4];       // 0x10C
    f32 tex_anim_offsets[4][2]; // 0x11C

    NUVERTEXDESCRIPTOR vtx_desc; // 0x13C

    union {
        struct {
            i16 shader_id;         // 0x140 — assigned by NuMtlUpdatePS
            i16 shader_variant_id; // 0x142 (-1 when unvarianted)
        };
        i16 shader_ids[2];
    };

    NUTEXANIMDATA tex_anim_desc[4]; // 0x144
    u8 unknown_194[4];              // 0x194..0x197
    i32 unknown_198;                // 0x198

    u8 unknown_19c[0x18]; // 0x19C..0x1B3
    u8 unknown_1b4;       // 0x1B4
    u8 filler_1b5[3];     // 0x1B5..0x1B7

    u8 flagsbits_1b8; // 0x1B8 (bitfield dword, accessed per-byte)
    u8 byte4;         // 0x1B9 (legacy name: alpha-test select bits)
    u8 flagsbits_1ba; // 0x1BA
    u8 flagsbits_1bb; // 0x1BB

    u32 field_1bc;        // 0x1BC
    u8 unknown_1c0[0x24]; // 0x1C0..0x1E3
    i32 field_1e4;        // 0x1E4
    i32 field_1e8;        // 0x1E8
    u8 unknown_1ec[0x1C]; // 0x1EC..0x207
} NUSHADERMTLDESC;

typedef struct nuvertexdescriptor_s {
    union {
        struct {
            u32 has_position : 1;

            u32 unknown_0_2 : 1;

            u32 has_normal : 1;
            u32 has_packed_normal : 1;
            u32 has_tangent : 1;
            u32 has_packed_tangent : 1;
            u32 has_binormal : 1;
            u32 has_packed_binormal : 1;

            u32 has_diffuse : 1;

            u32 unknown_1_2_4 : 2;
            u32 tex_coord_mode : 3;
            u32 unknown_1_64 : 1;
            u32 unknown_1_128 : 1;

            u32 unknown_2_1 : 1;
            u32 unknown_2_2 : 1;

            u32 has_no_transform : 1;

            u32 unknown_2_8 : 1;
            u32 unknown_2_16 : 1;
            u32 unknown_2_32 : 1;
            u32 unknown_2_64 : 1;
            u32 unknown_2_128 : 1;

            u32 unknown_3_1_2_3 : 3;
            u32 has_half_uvs : 1;
        };

        u32 flags;
    };
} NUVERTEXDESCRIPTOR;

struct nushaderobjectbase_s {
    i32 field0;
    i32 field1;
    u32 key;
    i32 field3;
};
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

typedef struct nutexanimdata_s {
    NUTEXANIM_MODE u_mode;
    NUTEXANIM_MODE v_mode;
    u8 padding_02[2];
    f32 u_amplitude;
    f32 v_amplitude;
    f32 u_frequency;
    f32 v_frequency;
} NUTEXANIMDATA;

enum NUTEXANIM_MODE : u8 {
    NUTEXANIM_MODE_NONE = 0,
    NUTEXANIM_MODE_LINEAR = 2,
    NUTEXANIM_MODE_SINE = 3,
    NUTEXANIM_MODE_COSINE = 4,
};

extern "C" void NuShaderManagerReleaseShader(NUSHADEROBJECT *slot);

extern "C" NUSHADEROBJECT *NuShaderManagerGetShaderById(i32 id);

extern "C" void *NuShaderManagerRetrieveShader(NUSHADERMTLDESC *desc, void *mtl);

extern "C" void *NuShaderManagerRetrieveShaderVariant(NUSHADERMTLDESC *desc, void *mtl, i32 variant);

NuVertexFormatPS *NuGetVertexDeclaration(NUVERTEXDESCRIPTOR vtx_desc);

// from saga nu2api/nu3d/numtl.cpp
// STUB: LEGOBATMAN 0x006ef910
// PC body diverges from saga (DX9 shader manager thiscalls on 0x9d08d0); not
// attempted
void NuMtlUpdatePS(numtl_s *mtl) {
    if (0 < mtl->tex_id) {
        mtl->shader_desc.diffuse_map_tex_id[0] = mtl->tex_id;

        i32 count = mtl->shader_desc.unknown_a8;
        if (count == 0) {
            count = 1;
        }
        mtl->shader_desc.unknown_a8 = count;

        // Vtx-desc tex-unit nibble: at least one unit.
        u8 b = ((u8 *)&mtl->shader_desc.vtx_desc)[1];
        u8 units = (b >> 3) & 7;
        if (units == 0) {
            units = 1;
        }
        ((u8 *)&mtl->shader_desc.vtx_desc)[1] = (b & 199) | (units << 3);
    }

    if ((((u8 *)&mtl->shader_desc.vtx_desc)[3] & 4) != 0) {
        mtl->shader_desc.flagsbits_1bb |= 0x80;
        mtl->shader_desc.flags |= 0x200000;
    }

    if (0 < mtl->shader_desc.shader_id) {
        NuShaderManagerReleaseShader(NuShaderManagerGetShaderById(mtl->shader_desc.shader_id));
    }
    if (0 < mtl->shader_desc.shader_variant_id) {
        NuShaderManagerReleaseShader(NuShaderManagerGetShaderById(mtl->shader_desc.shader_variant_id));
    }

    if (((char *)&mtl->attribs)[6] < 0 && mtl->display_list == NULL) {
        if (mtl->shader_desc.blend_op2 != 0xff) {
            ((u8 *)&mtl->shader_desc.vtx_desc)[2] |= 4;
            void *shader = NuShaderManagerRetrieveShader(&mtl->shader_desc, mtl);
            if (shader != NULL) {
                mtl->shader_desc.shader_id = *(i16 *)shader;
            }
        }
    } else if (mtl->shader_desc.blend_op2 != 0xff) {
        void *shader = NuShaderManagerRetrieveShaderVariant(&mtl->shader_desc, mtl, 0x10);
        if (shader != NULL) {
            mtl->shader_desc.shader_variant_id = -1;
            mtl->shader_desc.shader_id = *(i16 *)shader;
        }
    }

    mtl->vertex_decl = NuGetVertexDeclaration(mtl->shader_desc.vtx_desc);

    if (mtl->tex_id == 0) {
        i32 packed = ((i32)(mtl->diffuse_color.r * 255.0f) & 0xff) | 0xff000000 |
                     (((i32)(mtl->diffuse_color.g * 255.0f) & 0xff) << 8) |
                     (((i32)(mtl->diffuse_color.b * 255.0f) & 0xff) << 16);
        mtl->shader_desc.diffuse_color[0] = (NUCOLOUR32)packed;
    }
}
#endif

void NuMtlAnimateShaderMtlTextures(f32 frame_time);

void NuDisplayListAnimateMtls(f32 frame_time);

extern f32 FrameMaterialAnimationSpeed;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efa40
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v) {
  mtl->animation_offsets[layer][0] = u;
  mtl->animation_offsets[layer][1] = v;
}

extern f32 FrameShaderMaterialAnimationTime;
extern i32 FrameShaderMaterialFirstCall;
struct UnkAnimMtl {
  char pad[0x1d0];
  f32 animation_offsets[4][2];
};
struct UnkAnimGScene {
  char pad[0x158];
  i32 shader_texture_animation_enabled;
};
struct UnkAnimDisplay {
  char pad[0x4c];
  i32 material_count;
  UnkAnimMtl **display_materials;
  char pad2[0x24];
  UnkAnimGScene *gscene;
};
struct UnkAnimSceneList {
  i32 count;
  UnkAnimDisplay *scenes[1];
};
extern UnkAnimSceneList PCDisplaySceneList;

struct MtlShaderDescBlob {
  u32 w[0x82];
};
struct MtlColourView {
  char pad0[0x54];
  f32 r, g, b;
  char pad60[0xb4 - 0x60];
  MtlShaderDescBlob desc;
};

// FUNCTION: LEGOBATMAN 0x006efa60
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src) {
  mtl->desc = *src;
  f64 k = 255.0;
  f64 r = mtl->desc.w[5] & 0xff;
  f64 g = (mtl->desc.w[5] >> 8) & 0xff;
  f64 b = (mtl->desc.w[5] >> 16) & 0xff;
  mtl->r = (f32)(r / k);
  mtl->g = (f32)(g / k);
  mtl->b = (f32)(b / k);
}

// FUNCTION: LEGOBATMAN 0x006efac0
void NuMtlAnimateShaderMtlTextures(f32 frame_time) {
  i32 i;
  FrameShaderMaterialAnimationTime += frame_time;
  if (FrameShaderMaterialFirstCall != 0) {
    for (i = 0; i < PCDisplaySceneList.count; ++i) {
      UnkAnimDisplay *scene = PCDisplaySceneList.scenes[i];
      if (scene->gscene->shader_texture_animation_enabled != 0) {
        i32 j;
        for (j = 0; j < scene->material_count; ++j) {
          UnkAnimMtl *material = scene->display_materials[j];
          i32 layer;
          for (layer = 0; layer < 4; ++layer) {
            material->animation_offsets[layer][0] = 0.0f;
            material->animation_offsets[layer][1] = 0.0f;
          }
        }
      }
    }
    FrameShaderMaterialFirstCall = 0;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efb50
void NuMtlAnimate(f32 frame_time) {
  NuDisplayListAnimateMtls(frame_time * FrameMaterialAnimationSpeed);
  NuMtlAnimateShaderMtlTextures(frame_time);
}

#include "../numath/nuvec.h"

extern "C" f32 NuFsqrt(f32 f);

i32 NuAtan2D(f32 dx, f32 dy);

struct PS {
  u32 d[9];
};
struct MtlView {
  short in_use : 1;
  short flag_02 : 1;
  short flag_04 : 1;
  short flag_08 : 1;
  short sort_layer : 8;
  short rest : 4;
  u16 unknown_002;
  PS print_stream;
  u32 r28, r2c, r30, r34, r38, r3c;
  char pad[0x2c4 - 0x40];
};

struct Unk006efb80Obj {
  char pad0[0x74];
  i16 s74;
  char pad76[0xb8 - 0x76];
  i32 f_b8;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006efb80
i32 Unk006efb80Obj::Get() {
  if (s74 != 0)
    return s74;
  return f_b8;
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
static i32 g_unk_depth_mode;
static void FUN_006e5b20(i32 mode) {
  g_unk_depth_mode = mode;
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 2:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 3:
    PCDeviceSetRenderState(7, 0);
    break;
  }
}
void FUN_006e5bb0(i32 a);
void FUN_00692d10(i32 a, void *b);
extern u32 g_unk009a21c4[4];
extern u32 g_unk00b109c0[4];
extern i32 g_unk029dcd9c;
extern f32 g_unk009a195c;

struct Unk006efba0Mtl {
  char pad0[0x40];
  u32 attribs;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
};

// STUB: LEGOBATMAN 0x006efba0
void FUN_006efba0(Unk006efba0Mtl *m) {
  FUN_006e5b20((m->attribs >> 14) & 3);
  if (m->f1f0 & 0x100000) {
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 2);
    PCDeviceSetRenderState(0x19, 5);
  } else {
    u32 mode = (m->attribs >> 20) & 7;
    if (mode > 1) {
      if (mode == 5) {
        PCDeviceSetRenderState(0xf, 1);
        u32 a = ((m->attribs >> 23) & 0xff) * 2;
        if (a >= 0xff) {
          a = 0xff;
        }
        PCDeviceSetRenderState(0x18, a);
        PCDeviceSetRenderState(0x19, 7);
      } else {
        PCDeviceSetRenderState(0xf, 1);
        PCDeviceSetRenderState(0x18, 0);
        PCDeviceSetRenderState(0x19, 5);
      }
    } else {
      PCDeviceSetRenderState(0xf, 0);
    }
  }
  u32 flags = m->attribs;
  FUN_006e5bb0((flags >> 23) & 0xff);
  switch ((m->attribs >> 12) & 3) {
  case 0:
    PCDeviceSetRenderState(0x16, g_unk029dcd9c != 0 ? 2 : 3);
    break;
  case 1:
    PCDeviceSetRenderState(0x16, g_unk029dcd9c == 0 ? 2 : 3);
    break;
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    break;
  }
  g_unk00b109c0[0] = g_unk009a21c4[0];
  g_unk00b109c0[1] = g_unk009a21c4[1];
  g_unk00b109c0[2] = g_unk009a21c4[2];
  g_unk00b109c0[3] = g_unk009a21c4[3];
  FUN_00692d10(0x37, g_unk009a21c4);
  g_unk009a195c = -1.0f;
}

// STUB: LEGOBATMAN 0x006f0050
void fun_00601630(NUMTL *material, NUMTL *source) {
  MtlView *m = (MtlView *)material;
  u16 in_use = m->in_use;
  u16 flag_02 = m->flag_02;
  u16 flag_04 = m->flag_04;
  u16 flag_08 = m->flag_08;
  u16 sort_layer = m->sort_layer;
  u16 unknown_002 = m->unknown_002;
  PS ps = m->print_stream;
  u32 r28 = m->r28, r2c = m->r2c, r30 = m->r30, r34 = m->r34, r38 = m->r38,
      r3c = m->r3c;
  *m = *(MtlView *)source;
  m->in_use = in_use;
  m->flag_02 = flag_02;
  m->flag_04 = flag_04;
  m->flag_08 = flag_08;
  m->sort_layer = sort_layer;
  m->unknown_002 = unknown_002;
  m->print_stream = ps;
  m->r28 = r28;
  m->r2c = r2c;
  m->r30 = r30;
  m->r34 = r34;
  m->r38 = r30;
  m->r3c = r34;
}

// FUNCTION: LEGOBATMAN 0x006f01e0
void Unk_006f01e0(void) {}

extern i32 g_rndr_state_global_id;
extern u16 DAT_00b102e2;
extern i32 DAT_00b10514;
extern i32 DAT_00b10518;
extern f32 DAT_00b1051c;
extern f32 DAT_00b10520;
extern i32 DAT_00b10524;
extern f32 DAT_00b10528;
extern f32 DAT_00b1052c;
extern f32 DAT_00b10530;

// STUB: LEGOBATMAN 0x006f0220
void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i) {
  i32 id = g_rndr_state_global_id;
  u16 n = DAT_00b102e2;
  DAT_00b1051c = a;
  DAT_00b10520 = b;
  id += 1;
  DAT_00b10528 = g;
  n += 1;
  id += 1;
  DAT_00b1052c = h;
  n += 1;
  DAT_00b10518 = 1;
  DAT_00b10524 = c;
  DAT_00b10530 = i;
  DAT_00b10514 = 0;
  g_rndr_state_global_id = id;
  DAT_00b102e2 = n;
}

struct StartupMtl {
  char pad0[0x40];
  u32 word;
  u32 word2;
  char pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b;
  char pad60[0x70 - 0x60];
  f32 opacity;
  u16 tex_id;
  u16 sort_priority;
};
__declspec(noinline) NUMTL *NuMtlCreate(i32 count);
__declspec(noinline) void NuMtlUpdate(NUMTL *mtl);
extern StartupMtl *PCStartupMaterial1;
extern StartupMtl *PCStartupMaterial2;
// FUNCTION: LEGOBATMAN 0x006f0300
void NuRndrInitStartupMaterials(void) {
  PCStartupMaterial1 = (StartupMtl *)(StartupMtl *)NuMtlCreate(1);
  PCStartupMaterial1->diffuse_b = PCStartupMaterial1->diffuse_g =
      PCStartupMaterial1->diffuse_r = 1.0f;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x1000u) | 0x2000u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x8000u) | 0x4000u;
  PCStartupMaterial1->opacity = 0.999f;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & 0xfffffff1u) | 1u;
  PCStartupMaterial1->word2 = (PCStartupMaterial1->word2 & ~2u) | 1u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x200u) | 0x100u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x800u) | 0x400u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x10000u) | 0x20000u;
  PCStartupMaterial1->tex_id = 0;
  PCStartupMaterial1->sort_priority = 0x100;
  NuMtlUpdate((NUMTL *)PCStartupMaterial1);

  PCStartupMaterial2 = (StartupMtl *)(StartupMtl *)NuMtlCreate(1);
  PCStartupMaterial2->diffuse_b = PCStartupMaterial2->diffuse_g =
      PCStartupMaterial2->diffuse_r = 1.0f;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x1000u) | 0x2000u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x8000u) | 0x4000u;
  PCStartupMaterial2->opacity = 0.999f;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & 0xfffffff2u) | 2u;
  PCStartupMaterial2->word2 = (PCStartupMaterial2->word2 & ~2u) | 1u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x200u) | 0x100u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x800u) | 0x400u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x10000u) | 0x20000u;
  PCStartupMaterial2->tex_id = 0;
  PCStartupMaterial2->sort_priority = 0x100;
  NuMtlUpdate((NUMTL *)PCStartupMaterial2);
}

// FUNCTION: LEGOBATMAN 0x006f04e0
i32 Unk_006f04e0(void) { return 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727670
extern "C" void NuRndrAnglesBetweenPoints(NUVEC *direction, f32 *pitch,
                                          f32 *yaw) {
  *yaw = (f32)NuAtan2D(direction->x, direction->z);
  *pitch = (f32)NuAtan2D(-direction->y, NuFsqrt(direction->x * direction->x +
                                                direction->z * direction->z));
}

// FUNCTION: LEGOBATMAN 0x007276e0
void FUN_007276e0(NUVEC *v, f32 a, f32 b) {
  i32 ia = (i32)a;
  f32 sA = NuSinApprox(ia);
  f32 cA = NuSinApprox(ia + 0x4000);
  i32 ib = (i32)b;
  f32 sB = NuSinApprox(ib);
  f32 cB = NuSinApprox(ib + 0x4000);
  f32 t = v->y * sA + v->z * cA;
  v->y = v->y * cA - v->z * sA;
  v->z = t * cB - v->x * sB;
  v->x = v->x * cB + t * sB;
}

extern f32 g_NumtlUnk_85d3dc;
extern NUVEC g_NumtlUnk_29f1968[8];

// STUB: LEGOBATMAN 0x00727790
void FUN_00727790(NUVEC *v) {
  f32 pitch, yaw;
  f32 len;
  NuRndrAnglesBetweenPoints(v, &pitch, &yaw);
  if (pitch < g_NumtlUnk_85d3dc) {
    pitch = g_NumtlUnk_85d3dc;
  }
  f32 d = v->x * v->x + v->y * v->y + v->z * v->z;
  len = NuFsqrt(d);
  v->x = 0.0f;
  v->y = 0.0f;
  v->z = len;
  FUN_007276e0(v, pitch, yaw);
  NUVEC *p = g_NumtlUnk_29f1968;
  for (i32 i = 0; p < g_NumtlUnk_29f1968 + 8; i += 0x10000, p++) {
    i32 a = i / 8;
    p->x = NuSinApprox(a + 0x4000);
    p->y = -NuSinApprox(a);
    p->z = 0.0f;
    FUN_007276e0(p, pitch, yaw);
  }
}

// FUNCTION: LEGOBATMAN 0x00727b40
void NuMtlUpdate(NUMTL *mtl) {
  NuMtlUpdatePS(mtl);
  mtl->version++;
}

struct NuDynamicLight {
  unsigned int data[0x12f0 / 4];

  static void destroy(NuDynamicLight *light);
};

// GLOBAL: LEGOBATMAN 0x029f8ef0
extern NuDynamicLight g_dynamicLights[20];
// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];

// GLOBAL: LEGOBATMAN 0x029f4640
i32 numtl_renderplane;

// An empty function (0x006fceb0 is a lone `ret`), see nutexanm_gen.cpp.
static void NuErrorUnk006fceb0(...) {}

NUMTL *NuMtlCreatePoolPC(i32 count, u32 render_plane, i32 is_3d);

struct NUMTL_PS;
extern "C" void NuThreadCriticalSectionBegin(i32 cs);
extern "C" void NuThreadCriticalSectionEnd(i32 cs);
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
void FUN_006fceb0(void);
extern i32 g_unk029f45f4;
extern i32 g_unk029f44ac;
extern NUMTL_PS **g_unk029f44b0;

extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;

// STUB: LEGOBATMAN 0x00727b60
static __declspec(noinline) NUMTL_PS *FUN_00727b60(i32 count, u32 plane,
                                                   i32 is_3d) {
  NUMTL_PS *m = NULL;
  NUMTL_PS *prev = NULL;
  i32 i;
  if (count > 0) {
    u32 planebits = (plane & 0xff) << 4;
    u32 flag = (is_3d == 0) << 18;
    i32 n = count;
    do {
      u8 *p = NULL;
      u8 *q = g_unk029ee864;
      for (i = 0; i < g_unk029f189c; i++) {
        if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
          p = g_unk029ee864 + i * 0x2c4;
          break;
        }
        q += 0x2c4;
      }
      if (p == NULL) {
        FUN_006fceb0();
      }
      m = (NUMTL_PS *)p;
      memset(p, 0, 0x2c4);
      *(f32 *)(p + 0x54) = 1.0f;
      *(f32 *)(p + 0x58) = 1.0f;
      *(f32 *)(p + 0x5c) = 1.0f;
      *(f32 *)(p + 0x70) = 1.0f;
      *(u32 *)(p + 0x44) |= 0x10;
      *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
      *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
      if (is_3d != 0) {
        NuThreadCriticalSectionBegin(g_unk029f45f4);
        if (g_unk029f44ac == 0x80) {
          FUN_006fceb0();
        } else {
          g_unk029f44b0[g_unk029f44ac] = m;
          g_unk029f44ac++;
          NuThreadCriticalSectionEnd(g_unk029f45f4);
        }
      } else {
        *(u32 *)(p + 0x44) |= 0x800000;
      }
      *(u32 *)(p + 0x1f0) = (*(u32 *)(p + 0x1f0) & 0xfffbffff) | flag;
      *(NUMTL_PS **)(p + 0x30) = prev;
      prev = m;
    } while (--n != 0);
  }
  NuMtlCreatePS(m, is_3d);
  return m;
}

// STUB: LEGOBATMAN 0x00727cc0
NUMTL_PS *FUN_00727cc0(u32 *pool, i32 is_3d) {
  u32 a = (*pool + 0xf) & ~0xf;
  NUMTL_PS *m = (NUMTL_PS *)a;
  *pool = a + 0x2c4;
  memset(m, 0, 0x2c4);
  u8 *b = (u8 *)m;
  *(f32 *)(b + 0x54) = 1.0f;
  *(f32 *)(b + 0x58) = 1.0f;
  *(f32 *)(b + 0x5c) = 1.0f;
  *(f32 *)(b + 0x70) = 1.0f;
  *(u32 *)(b + 0x44) |= 0x10;
  *(u16 *)b &= 0xfffb;
  *(u32 *)(b + 0x40) = (*(u32 *)(b + 0x40) & 0xbf9e2fd0) | 0x3f962010;
  if (is_3d != 0) {
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    if (g_unk029f44ac == 0x80) {
      FUN_006fceb0();
    } else {
      g_unk029f44b0[g_unk029f44ac] = m;
      g_unk029f44ac++;
      NuThreadCriticalSectionEnd(g_unk029f45f4);
    }
  } else {
    *(u32 *)(b + 0x44) |= 0x800000;
  }
  *(u32 *)(b + 0x1f0) ^=
      ((*(u32 *)(b + 0x1f0) ^ ((is_3d == 0) << 18)) & 0x40000);
  NuMtlCreatePS(m, is_3d);
  return m;
}

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00727d90
NUMTL *NuMtlCreate(i32 count) {
  return NuMtlCreatePoolPC(count, numtl_renderplane, 0);
}

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00727db0
NUMTL *NuMtlCreateEx(i32 count, u32 plane) {
  return NuMtlCreatePoolPC(count, plane, 0);
}

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00727dd0
NUMTL *NuMtlCreate3D(i32 count) {
  return (NUMTL *)FUN_00727b60(count, numtl_renderplane, 1);
}

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00727df0
NUMTL *NuMtlCreateEx3D(i32 count, u32 plane) {
  return NuMtlCreatePoolPC(count, plane, 1);
}

// FUNCTION: LEGOBATMAN 0x00727ea0
extern f32 g_unk_009a7284;
void SetUnk009a7284(f32 v) { g_unk_009a7284 = v; }

// STUB: LEGOBATMAN 0x00727f20
// matches (tested) once some other function in this TU calls the empty static
// NuErrorUnk006fceb0 with a pointer argument; until then VC8 drops the call.
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane) {
  if (render_plane >= 0x18 || render_plane < 0)
    NuErrorUnk006fceb0();
  i32 previous_render_plane = numtl_renderplane;
  numtl_renderplane = render_plane;
  return previous_render_plane;
}

// from saga nu2api/nu3d/nu3d_includes.cpp
typedef struct nugscn_s NUGSCN;
typedef struct nunativetex_s {
  i32 width;
  i32 height;
  u8 checksum[16];
  i32 ref_count;
  void *image_data;
  u32 size;
  i32 platform;
} NUNATIVETEX;
// GLOBAL: LEGOBATMAN 0x029f1884
extern NUNATIVETEX **g_unk029f1884;

extern int g_unk_009a7280;

// FUNCTION: LEGOBATMAN 0x00727f40
void SetUnk009a7280(int v) { g_unk_009a7280 = v; }

#include <stddef.h>
extern i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029f1aac
extern i32 *g_unk029f1aac;
// GLOBAL: LEGOBATMAN 0x029e6510
extern i32 g_unk029e6510;
void NuTexUpdateSize(NUNATIVETEX *tex);

struct nulst_s;
struct nulstnode_s;
nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);
void NuLstFree(nulstnode_s *node);
struct Unk71fe90Obj;
void FUN_0071fe90(Unk71fe90Obj *obj);
extern struct nulst_s *g_unk029f4644;
struct MtlFlags {
  short in_use : 1;
};
struct MtlVarRec {
  MtlFlags *material;
  void *original;
};

struct Unk728050Obj {
  char pad[0x1f0];
  int key;
};
struct Unk728050Node {
  Unk728050Obj *obj;
  void *tag;
};
void FUN_00727f80(Unk728050Obj *a, void *b);

nulstnode_s *NuLstAlloc(nulst_s *list);
struct Unk727f80Mtl {
  char pad0[0x28];
  i32 f28;
  i32 f2c;
  char pad1[0x1f0 - 0x30];
  i32 key;
  i16 s1f4;
  i16 s1f6;
  char pad2[0x2bc - 0x1f8];
  i32 f2bc;
  i16 s2c0;
};
struct Unk727f80Node {
  Unk727f80Mtl *mtl;
  Unk727f80Mtl *src;
  i32 key;
};
i32 FUN_007a46d0(i32 a, i32 b);
void _NuMtlUpdatePS(Unk727f80Mtl *mtl);

// STUB: LEGOBATMAN 0x00727f80
void FUN_00727f80(Unk728050Obj *a, void *b) {
  Unk727f80Node *node = (Unk727f80Node *)NuLstAlloc(g_unk029f4644);
  Unk727f80Mtl *m = (Unk727f80Mtl *)FUN_00727b60(1, numtl_renderplane, 1);
  Unk727f80Mtl *src = (Unk727f80Mtl *)b;
  node->mtl = m;
  node->src = src;
  node->key = ((Unk727f80Mtl *)a)->key;
  i32 t2c = m->f2c;
  i32 t28 = m->f28;
  *m = *src;
  m->f2c = t2c;
  if (src->key != ((Unk727f80Mtl *)a)->key) {
    node->mtl->s1f4 = 0;
    node->mtl->s1f6 = 0;
    node->mtl->key = ((Unk727f80Mtl *)a)->key;
  }
  node->mtl->f2c = t2c;
  node->mtl->f28 = t28;
  *(u16 *)node->mtl |= 1;
  node->mtl->f2bc = FUN_007a46d0(node->mtl->key, 0);
  _NuMtlUpdatePS(node->mtl);
  node->mtl->s2c0 += 1;
}

// FUNCTION: LEGOBATMAN 0x00728050
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b) {
  for (;;) {
    Unk728050Node *n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, 0);
    while (n != 0) {
      if (n->tag == b && n->obj->key == a->key) {
        return n->obj;
      }
      n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)n);
    }
    FUN_00727f80(a, b);
  }
}

// FUNCTION: LEGOBATMAN 0x007280b0
void NuMtlDestroy(MtlFlags *material) {
  material->in_use = 0;
  FUN_0071fe90((Unk71fe90Obj *)material);
  MtlVarRec *entry = (MtlVarRec *)NuLstGetNext(g_unk029f4644, 0);
  while (entry != 0) {
    MtlVarRec *next =
        (MtlVarRec *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)entry);
    if (entry->original == material) {
      entry->material->in_use = 0;
      FUN_0071fe90((Unk71fe90Obj *)entry->material);
      NuLstFree((nulstnode_s *)entry);
    }
    entry = next;
  }
}

#include <string.h>
extern "C" void NuTexInitExPS(VARIPTR *buffer);

// FUNCTION: LEGOBATMAN 0x00728110
void NuMtlInitDefault(char *m) {
  if (m == 0) {
    return;
  }
  memset(m, 0, 0x208);
  *(u32 *)(m + 0x1b8) |= 0x1000;
  *(f32 *)(m + 0x24) = 1.0f;
  *(u32 *)m = 0x1000;
  *(i32 *)(m + 0x14) = -1;
  *(u32 *)(m + 0x13c) |= 0x101;
  *(i32 *)(m + 0x10c) = -1;
  *(i32 *)(m + 0x110) = -1;
  *(i32 *)(m + 0x114) = -1;
  *(i32 *)(m + 0x118) = -1;
}

// STUB: LEGOBATMAN 0x00728170
void NuTexInitEx(VARIPTR *buffer, i32 count) {
  NUNATIVETEX **list;
  i32 *order;
  u32 a;
  g_unk029ee878 = count;
  a = buffer->addr + 3;
  list = (NUNATIVETEX **)(a & ~3u);
  g_unk029f1884 = list;
  buffer->addr = (a & ~3u) + count * sizeof(*list);
  memset(list, 0, count * sizeof(*list));
  a = buffer->addr + 3;
  order = (i32 *)(a & ~3u);
  g_unk029f1aac = order;
  buffer->addr = (a & ~3u) + count * sizeof(*order);
  memset(order, 0, count * sizeof(*order));
  g_unk029e6510 = 0;
  NuTexInitExPS(buffer);
}

// FUNCTION: LEGOBATMAN 0x00728220
i32 Unk_AddNativeTex(NUNATIVETEX *tex) {
  if (tex == NULL) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      i32 *ids = g_unk029f1aac;
      g_unk029f1884[i] = tex;
      i32 n = g_unk029e6510;
      ids[i] = n;
      g_unk029e6510 = n + 1;
      NuTexUpdateSize(tex);
      return i + 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00728280
i32 NuTexGetWidth(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->width;
}

// FUNCTION: LEGOBATMAN 0x007282a0
i32 NuTexGetHeight(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->height;
}

// FUNCTION: LEGOBATMAN 0x007282c0
NUNATIVETEX *NuTextureGetDimensions(i32 tex_id) {
  if (tex_id <= 0)
    return 0;
  return g_unk029f1884[tex_id - 1];
}

// FUNCTION: LEGOBATMAN 0x007282e0
void NuTexAddReference(i32 tex_id, NUGSCN *scene) {
  if (tex_id <= 0)
    return;
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  if (tex != 0) {
    tex->ref_count++;
  }
}

void NuTexUnk006e61e0(NUNATIVETEX *tex);

static void NuTexDecRef(NUNATIVETEX *t) {
  if (t != 0) {
    (*(volatile i32 *)&t->ref_count)--;
  }
}

// STUB: LEGOBATMAN 0x00728460
void NuTexRelease(i32 tex_id) {
  NUNATIVETEX *tex;
  if (tex_id > 0 && (tex = g_unk029f1884[tex_id - 1]) != 0 &&
      tex->ref_count > 0) {
    NuTexDecRef(tex);
  } else {
    NuTexUnk006e61e0(g_unk029f1884[tex_id - 1]);
    g_unk029f1884[tex_id - 1] = 0;
  }
}

struct nueffecttex_s;
extern i32 g_unk009d0a10;
extern i32 g_unk009d0a14;
extern void Unk_006e4790(i32 a, i32 b);
extern i32 Unk_006e47a0(void);
extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
struct Unk006fa630Src;
extern i32 FUN_006fa630(nueffecttex_s *src);

// FUNCTION: LEGOBATMAN 0x007284b0
void FUN_007284b0(i32 a, i32 b) {
  Unk_006e4790(a, b);
  i32 w = g_unk009d0a10;
  i32 h = g_unk009d0a14;
  BeginUnk009d58f4Section();
  nueffecttex_s *tex = NuEffectTexCreate2D(w, h, 1, 1, 1);
  EndUnk009d58f4Section();
  Unk_006e47a0();
  FUN_006fa630(tex);
}

// STUB: LEGOBATMAN 0x007287d0
void FUN_007287d0(f32 *dst, f32 *src, i32 n) {
  f32 *end = src + n * 4;
  if (((i32)((u8 *)end - (u8 *)src) + 0xf) / 16 >= 4) {
    f32 *lim = end - 12;
    do {
      dst[0] = src[0];
      dst[1] = src[1];
      dst[2] = src[2];
      dst[3] = src[3];
      dst[4] = src[4];
      dst[5] = src[5];
      dst[6] = src[6];
      dst[7] = src[7];
      dst[8] = src[8];
      dst[9] = src[9];
      dst[10] = src[10];
      dst[11] = src[11];
      dst[12] = src[12];
      dst[13] = src[13];
      dst[14] = src[14];
      dst[15] = src[15];
      src += 16;
      dst += 16;
    } while (src < lim);
  }
  for (; src < end; src += 4, dst += 4) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
  }
}

// FUNCTION: LEGOBATMAN 0x0072b040
void NuDynamicLight::destroy(NuDynamicLight *light) {
  for (int i = 0; i < 20; i++) {
    if (&g_dynamicLights[i] == light) {
      g_dynamicLightUsed[i] = 0;
    }
  }
}

#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_BUFFER { // size 0x10
  i32 joint_count;           // 0x0
  i16 max_joints;            // 0x4
  u8 use_quaternions;        // 0x6
  u8 pad_07;                 // 0x7

  union { // size 0x4
    ANI3_JOINT *joints;
    f32 *animation_values;
  }; // 0x8

  u8 *joint_flags; // 0xc
} ANI3_BUFFER;

extern ANI3_BUFFER *globalbuffer;

extern i32 MaxAnimJoints;

void buildBitCountTable(void);

struct Unk6eaf10;
void FUN_006eaf10(Unk6eaf10 *o);

struct Unk72b080Buf {
  char pad0[8];
  Unk6eaf10 *f8;
  char padc[4];
  u8 *f10;
  u8 *f14;
  char pad18[0x44 - 0x18];
};

struct Unk72b080 {
  char pad0[0x160];
  f32 minv[4];
  f32 maxv[4];
  char pad180[0x284 - 0x180];
  Unk72b080Buf *bufs[2];
  Unk6eaf10 *srcs[2];
  char pad294[0x2cc - 0x294];
  i32 f2cc;
  void Init(u32 *mem, u32 end);
};

extern f32 g_unk008675bc;
extern f32 g_unk00868414;

// STUB: LEGOBATMAN 0x0072b080
void Unk72b080::Init(u32 *mem, u32 end) {
  f2cc = 0;
  u32 a = *mem + 0xf;
  u32 c = (a & 0xfffffff0) + 0x20;
  u8 *base = (u8 *)((c + 0xf) & 0xfffffff0);
  u8 *hdr = (u8 *)(a & 0xfffffff0);
  *mem = (((c + 0xf) & 0xfffffff0) + 0x88);
  for (i32 i = 0; i < 2; i++) {
    bufs[i] = (Unk72b080Buf *)(base + i * 0x44);
    hdr[i * 0x10] = 0x8d;
    *(u32 *)(hdr + i * 0x10 + 4) = 0;
    hdr[i * 0x10 + 1] = 1;
    memset(bufs[i], 0, 0x44);
    bufs[i]->f10 = hdr + i * 0x10;
    bufs[i]->f14 = hdr + i * 0x10;
    bufs[i]->f8 = srcs[i];
    Unk72b080Buf *bf = bufs[i];
    FUN_006eaf10(bf->f8);
    bf->f14 = bf->f10;
  }
  f32 mn = g_unk008675bc;
  minv[0] = mn;
  minv[1] = mn;
  minv[2] = mn;
  minv[3] = mn;
  f32 mx = g_unk00868414;
  maxv[0] = mx;
  maxv[1] = mx;
  maxv[2] = mx;
  maxv[3] = mx;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c1c0
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
  ANI3_BUFFER *header;
  buildBitCountTable();
  MaxAnimJoints = max_joints;

  header = (ANI3_BUFFER *)((buffer->addr + 15u) & ~15u);
  buffer->addr = ((buffer->addr + 15u) & ~15u) + sizeof(ANI3_BUFFER);
  header->joints = (ANI3_JOINT *)((buffer->addr + 15u) & ~15u);
  buffer->addr =
      ((buffer->addr + 15u) & ~15u) + (u32)max_joints * sizeof(ANI3_JOINT);
  header->joint_flags = buffer->u8_ptr;
  buffer->addr += (u32)max_joints;
  header->max_joints = (i16)max_joints;
  header->joint_count = 0;
  globalbuffer = header;
}

#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;

// FUNCTION: LEGOBATMAN 0x00728430
i32 NuTexRegisterDimensions(NUNATIVETEX *tex) {
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      g_unk029f1884[i] = tex;
      return i + 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f4644
extern struct nulst_s *g_unk029f4644;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

// FUNCTION: LEGOBATMAN 0x00727f50
void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end) {
  g_unk029f4644 = NuLstCreateBuff(count, 0xc, buffer, *end, 0x10);
}

extern i32 g_unk029f3ee0;
void FUN_0070b740(void *a, u32 base, u32 extra);

struct AnimFixHdr0072c390 {
  u32 magic;
  i16 w4;
  i16 w6;
  char pad8[4];
  u32 *tab_c;
  u8 *flags_10;
  u32 p14;
};

#define FIX0072C390(lv, T)                                                     \
  if (lv)                                                                      \
    lv = (T)((u32)lv + base);                                                  \
  else                                                                         \
    lv = 0
#define FIXT0072C390(lv, T) lv = lv ? (T)((u32)lv + base) : 0

struct Fix0072c220C {
  int w0;
  u32 w4;
  u32 *w8;
  char c;
};
struct Fix0072c220B {
  int cnt;
  char pad4[4];
  u32 *arr;
};
struct Fix0072c220A {
  char pad0[4];
  u32 w4;
  i32 cnt;
  u32 *tab;
};

// FUNCTION: LEGOBATMAN 0x0072c220
Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base) {
  if (g_unk029f3ee0 == 0) {
    buildBitCountTable();
  }
  if (a != NULL) {
    a = (Fix0072c220A *)((u32)a + base);
  } else {
    a = 0;
  }
  a->w4 = a->w4 ? a->w4 + base : 0;
  a->tab = a->tab ? (u32 *)((u32)a->tab + base) : 0;
  if (a->tab != NULL) {
    for (i32 i = 0; i < a->cnt; i++) {
      u32 *t = &a->tab[i];
      *t = a->tab[i] ? *t + base : 0;
      if (a->tab[i] != 0) {
        Fix0072c220B *b = (Fix0072c220B *)a->tab[i];
        b->arr = b->arr ? (u32 *)((u32)b->arr + base) : 0;
        if (b->arr != NULL) {
          for (i32 j = 0; j < b->cnt; j++) {
            u32 *u = &b->arr[j];
            *u = b->arr[j] ? *u + base : 0;
            if (b->arr[j] != 0) {
              Fix0072c220C *c = (Fix0072c220C *)b->arr[j];
              c->w4 = c->w4 ? c->w4 + base : 0;
              c->w8 = c->w8 ? (u32 *)((u32)c->w8 + base) : 0;
              if (c->w8 != NULL) {
                for (i32 k = 0; k < c->c; k++) {
                  u32 *v = &c->w8[k];
                  *v = c->w8[k] ? *v + base : 0;
                  if (c->w8[k] != 0) {
                    u32 *d = (u32 *)c->w8[k];
                    d[1] = d[1] ? d[1] + base : 0;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return a;
}

// STUB: LEGOBATMAN 0x0072c390
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *h, u32 base, i32 mode,
                                 u32 extra) {
  if (g_unk029f3ee0 == 0) {
    buildBitCountTable();
  }
  FIX0072C390(h, AnimFixHdr0072c390 *);
  if (h != NULL) {
    if ((h->magic & 0xffffff00) == 0x414e4900) {
      if (mode != 0) {
        FUN_0070b740(h, base, extra);
      } else {
        FUN_0070b740(h, (u32)h, extra);
      }
      return h;
    }
    FIXT0072C390(h->tab_c, u32 *);
    FIXT0072C390(h->flags_10, u8 *);
    FIXT0072C390(h->p14, u32);
    i32 n = h->w6 * h->w4;
    for (i32 i = 0; i < n; i++) {
      if (h->flags_10[i] != 0) {
        u32 **e = (u32 **)&h->tab_c[i];
        FIXT0072C390(*e, u32 *);
        FIXT0072C390((*e)[0], u32);
        FIXT0072C390((*e)[1], u32);
        FIXT0072C390((*e)[2], u32);
      }
    }
  }
  return h;
}
