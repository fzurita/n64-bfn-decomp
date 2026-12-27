/* Merged Pure-C TU: main/gfx/dl_renderer (19 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"
#include "bfn_constants.h"
#include "f5_gfx_flags.h"
#include "f5_gbi.h"
#include "f5_fpu_intrinsics.h"
#ifdef PC_PORT
#include <stdio.h>
#endif
#include "n64_hw.h"

/* TU-local GBI / RSP DMA / texture flag constants */
#define F5_SEG_ADDR_MASK          0xFFFFFFU
#define F5_DEFAULT_PRIM_DEPTH     0x7FE0
#define F5_TEX_FLAG_MIP_OR_ZMODE  0xAC000000U
#define F5_G_CLR_CULL_BACK        0xFFFFDFFFU
#define F5_G_CULL_BACK_BIT        0x2000
#define F5_G_DMA_VTX_BASE         0x01117000U
#define F5_G_DMA_NORM_BASE        0x01038000U
#define F5_G_DMA_ATTR_BASE        0x01048000U
#define F5_G_DMA_MTX_MAIN         0x0105C03FU
#define F5_G_DMA_MTX_PROJ         0x010E403FU
#define F5_G_DMA_LIGHT_HDR        0x013B0000U
#define F5_G_DMA_LIGHT_DATA       0x01300000U
#define F5_G_DMA_COL32_BASE       0x01248000
#define F5_G_DMA_COL16_BASE       0x01A48000
#define F5_G_DMA_HOB_VTX_BASE     0x010C2800U
#define F5_G_QUAD_TEX_CMD         0xB4000600U
#define F5_G_SETCOMBINE_SHADE_HI  F5_GBI_CMD(G_SETCOMBINE, 0xFFFFFFU)
#define F5_G_SETCOMBINE_SHADE_LO  0xFFFE793CU
#define F5_G_MW_MODRGBA           F5_GBI_CMD(G_MOVEWORD, 0x0005A8U)
#define F5_G_MW_TEXSUBDL          F5_GBI_CMD(G_MOVEWORD, 0x00058CU)
#define F5_G_MW_SEG_OBJ_BASE      F5_GBI_CMD(G_MOVEWORD, 0x000154U)
#define F5_G_MW_MTX_SLOT_A        F5_GBI_CMD(G_MOVEWORD, 0x000158U)
#define F5_G_MW_MTX_SLOT_B        F5_GBI_CMD(G_MOVEWORD, 0x00015CU)
#define F5_G_MW_SEG_CLIP_A        F5_GBI_CMD(G_MOVEWORD, 0x000128U)
#define F5_G_MW_SEG_CLIP_B        F5_GBI_CMD(G_MOVEWORD, 0x00012CU)
#define F5_G_MW_SEG_STATE         F5_GBI_CMD(G_MOVEWORD, 0x00011CU)
#define F5_G_MW_SCISSOR_BYPASS    F5_GBI_CMD(G_MOVEWORD, 0x000120U)
#define F5_G_SETCIMG_ZBUF_16B     F5_GBI_CMD(G_SETCIMG, 0x100000U)
#define F5_G_COORD_10BIT_MASK     0x3FFU

extern void pc_gfx_tag_texrect_mode(u32 dl_phys, s32 mode);
static s32 g_pc_quad_texrect_mode = 0;
static u32 g_pc_frame_tick = 1U;
static u32 g_pc_cam_pass_idx = 0U;
#define F5_G_RM_FILL_MODE         0x0F0A4000U
#define F5_G_CYCLE_FILL           0x00300000U
#define F5_G_SETCIMG_RGBA16       F5_GBI_CMD(G_SETCIMG, 0x100000U)
#define F5_G_PIPE_MAT_TAG         F5_GBI_CMD(G_RDPPIPESYNC, 0x000001U)
#define F5_G_OTHERMODE_ZMODE      F5_GBI_CMD(G_SETOTHERMODE_H, 0x041D00U)
#define F5_G_OTHERMODE_BLEND_A    F5_GBI_CMD(G_SETOTHERMODE_H, 0x001801U)
#define F5_G_OTHERMODE_BLEND_B    F5_GBI_CMD(G_SETOTHERMODE_H, 0x001A01U)
#define F5_G_MW_DEPTH_NORM        F5_GBI_CMD(G_MOVEWORD, 0x00014CU)
#define F5_G_MW_FOG_SCALE         F5_GBI_CMD(G_MOVEWORD, 0x000160U)
#define F5_G_MW_FOG_OFFSET        F5_GBI_CMD(G_MOVEWORD, 0x000164U)
#define F5_G_MW_STAMP_PAIR_LO     F5_GBI_CMD(G_MOVEWORD, 0x0005B0)
#define F5_G_MW_STAMP_PAIR_HI     F5_GBI_CMD(G_MOVEWORD, 0x0005B4)
#define F5_G_DMA_RSP_PARAMS       0x0100F007U
#define F5_G_DMA_VIEWPORT         0x0101300FU
#define F5_G_DMA_NORM_FULL        0x010380FFU
#define F5_G_DMA_ATTR_FULL        0x010480FFU
#define F5_G_DMA_HOB_VTX_FULL     0x010B00FFU
#define F5_G_DMA_HOB_AUX_A        0x010C000FU
#define F5_G_DMA_HOB_AUX_B        0x010C180FU
#define F5_G_DMA_COL32_ALT        0x01648000
#define F5_G_DMA_COL16_ALT        0x01E48000
#define F5_G_STREAM_DMA_HDR       0x02000100U
#define F5_G_TRI_BATCH_EX         0x05010000U
#define F5_G_DL_PUSH_LINK         0x07000000U
#define F5_G_QUAD_UNLIT_CMD       0xB4000400U
#define F5_G_FILL_ZBUF_CLEAR      0xFFFCFFFCU
#define F5_G_FILL_BLACK_PAIR      0x00010001U
#define F5_G_SETCOMBINE_ALT_LO    0xFFFE7638U
#define F5_G_LIGHT_HDR_DISABLE    0xFF000000U
#define F5_G_PRIM_TRI_NORM_BIT    0x200
#define F5_G_PRIM_TRI_SMOOTH_BIT  0xA00
#define F5_G_PERSP_ENABLE         0x80000
#define F5_G_TLUT_EN_RGBA16       0x2000
#define F5_G_GEOM_PERSP_BIT       0x1000
#define F5_G_COORD_12BIT_MASK     0xFFF
#define F5_G_FILLRECT_COORD_MASK  0x3FF
#define F5_RSP_VTX_STRIDE         0x28
#define F5_RSP_VTX_DMEM_BASE      0x600
#define F5_RSP_VTX_BATCH_CAP      0x20
#define F5_RSP_LIGHT_DMEM_BASE    0xB00
#define F5_RSP_DMA_ALIGN8_MASK    0x1F8
#define F5_RSP_DMA_ALIGN16_MASK   0x1F0
#define F5_RSP_DMA_LEN_MASK       0xFF
#define F5_DL_STREAM_CHUNK_MAX    0x100
#define F5_DL_STAGE_BUF_SIZE      0x800
#define F5_DESC_CHUNK_CAP         0x40
#define F5_DESC_CHUNK_BYTES       0x208
#define F5_MTX_BYTES              0x40
#define F5_XFORM_REC_STRIDE       0x30
#define F5_SEG_BUCKETS_INIT_SIZE  0x600
#define F5_VTX_IDX_MASK           0x7FFF
#define F5_VTX_IDX_STAMP_BIT      0x8000
#define F5_U16_MASK               0xFFFF
#define F5_U16_MASK_U             0xFFFFU
#define F5_U8_MASK                0xFF
#define F5_U8_MASK_U              0xFFU
#define F5_RGBA_WHITE             0xFFFFFFFFU
#define F5_RGBA_RGB_MASK          0xFFFFFF00U
#define F5_RGBA_ALPHA_OPAQUE      0xFF
#define F5_RGBA_ALPHA_OPAQUE_U    0xFFU
#define F5_RGBA5551_R_MASK        0xF800
#define F5_RGBA5551_G_MASK        0x7C0
#define F5_RGBA5551_B_MASK        0x3E
#define F5_MAT_EMIT_MODE_STD      0xA
#define F5_TEX_STATE_ALT_BIT      0x80
#define F5_TEX_STATE_ALT_2CYCLE   0x82
#define F5_VTX_BATCH_TAG          0x18
#define F5_SPRITE_BATCH_TAG       0x15
#define F5_HOB_BATCH_TAG_SPRITE   0x24U
#define F5_HOB_BATCH_TAG_MESH     0x27U
#define F5_HOB_SUB_AUX_B_FLAG     0x4000
#define F5_OBJ_FLAG_CACHED_DL     0x10
#define F5_OBJ_FLAG_CACHE_MASK    0x18
#define F5_OBJ_FLAG_CACHE_MASK_U  0x18U
#define F5_OBJ_FLAG_COMPACT_VTX   0x100
#define F5_OBJ_FLAG_HOB_MODEL     0x200
#define F5_OBJ_FLAG_SPRITE        0x800
#define F5_OBJ_FLAG_Z_SORT_XLU    0x1000
#define F5_OBJ_FLAG_ALPHA_PASS    0x2000
#define F5_OBJ_FLAG_NO_FOG        0x10000
#define F5_OBJ_FLAG_STATIC_DL     0x100000
#define F5_OBJ_FLAG_HOB_MODE_BITS 0x280000
#define F5_OBJ_FLAG_LAYER_2D      0x40000000
#define F5_RFLAG_ENV_COLOR_ALT    0x10
#define F5_RFLAG_NORM_S8          0x80
#define F5_RFLAG_LIT_STAMP_MASK   0x102
#define F5_RFLAG_TEX_BUCKET_EN    0x200
#define F5_RFLAG_ENV_ALPHA_ONLY   0x400
#define F5_RFLAG_LIGHT_PASS_TWO   0x800
#define F5_RFLAG_XFORM_LIGHT_EN   0x1000
#define F5_RFLAG_NO_CHILD_CULL    0x2000
#define F5_PRIM_FLAG_VTX_COLOR    0x10
#define F5_PRIM_FLAG_SMOOTH_SHADE 0x20
#define F5_PRIM_FLAG_COL_OR_SHADE 0x30
#define F5_PRIM_FLAG_LIT_NORMALS  0x40
#define F5_PRIM_FLAG_SMOOTH_LIT   0x60
#define F5_PRIM_FLAG_DOUBLE_SIDED 0x80
#define F5_PRIM_FLAG_SKIP         0x100
#define F5_PRIM_FLAG_QUAD_STRIP   0x800
#define F5_LAYER_FLAG_CULL_MODE   0xC
#define F5_LAYER_FLAG_TILE_PAL    0x10
#define F5_LAYER_FLAG_POINT_SAMP  0x20
#define F5_LAYER_FLAG_PRIM_COLOR  0x40
#define F5_LAYER_FLAG_SUBTILE     0x80
#define F5_LAYER_FLAG_ALPHA_MOD   0x100
#define F5_LAYER_FLAG_SORT_MAT    0x200
#define F5_LAYER_FLAG_CTR_PIVOT   0x400
#define F5_LAYER_FLAG_TILE_ALPHA  0x800
#define F5_LAYER_FLAG_SCISSOR     0x1000
#define F5_LAYER_FLAG_FLIP_X      0x2000
#define F5_LAYER_FLAG_FLIP_Y          0x4000
#define F5_LAYER_FLAG_PC_MODE_MASK    0xC0000000U
#define F5_LAYER_FLAG_PC_STRETCH      0x40000000U
#define F5_LAYER_FLAG_PC_ANCHOR_LEFT  0x80000000U
#define F5_LAYER_FLAG_PC_ANCHOR_RIGHT 0xC0000000U
#define F5_RM_FLAG_NO_TLUT        0x8000
#define F5_RM_FLAG_ZBUF_UPD       0x80000
#define F5_RM_FLAG_PERSP          0x200000
#define F5_RM_FLAG_BLEND_A_MASK   0x1C00000
#define F5_RM_FLAG_BLEND_B_MASK   0xE000000
#define F5_RM_FLAG_CULL_MODE_MASK 0x30000000
#define F5_RM_LAYER_BASE          0x210000
#define F5_RM_LAYER_FILTER        0x230000
#define F5_RM_LAYER_BLEND         0x40000
#define F5_DPC_CLR_CTRS           0x1C0
#define F5_VP_DEPTH_HALF_MAX      0x1FF
#define F5_RECT_FLAG_FILL_RECT    0x80
#define F5_HOB_STATE_FLAG_QUEUED  0x2000U
#define F5_XFORM_IDX_MASK         0xFFF
#define F5_XFORM_FLAGS_HI_MASK    0xF000U
#define F5_PASS_CMD_PAIR_MASK     0x00FFFF00U
#define F5_PRIM_STRIDE_WORD_MASK  0x3F000000
#define F5_INIT_FLAG_NO_ALT_MODE  0x200
#define F5_U16_HI_MASK_U          0xFFFF0000U

typedef struct MeshSubDescHdr {
    u32 flags;
    u32 layout;
    u16 mat_idx;
    u8 vert_count;
    u8 pad_0b;
} MeshSubDescHdr;

typedef struct 
{
    u32 w0;
    u32 w1;
} Vtx;
typedef struct RectCmd {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u8 r;
    u8 g;
    u8 b;
    u8 flags;
} RectCmd;
typedef struct StampNode {
    u32 next;
    u32 dl_start_addr;
    u32 mtx_a;
    u32 mtx_b;
    u32 desc;
} StampNode;
typedef struct GfxDlFrameSeal {
    u32 dl_cmd_word;
    u32 dl_arg_word;
} GfxDlFrameSeal;
typedef struct DisplayListChunkDlFrameSeal {
    u32 next;
    u32 prev;
    GfxDlFrameSeal cmds[31];
} DisplayListChunkDlFrameSeal;
typedef struct Mtx64 {
    u8 raw[F5_MTX_BYTES];
} Mtx64;
typedef struct XformSceneNode {
    u32 sibling;
    u32 pad_4;
    u32 child;
    u32 part_head;
} XformSceneNode;
typedef struct XformPart {
    u32 pad_0;
    f32 matrix[4][3];
} XformPart;
typedef struct Mtx4x3 {
    f32 matrix[4][3];
} Mtx4x3;
typedef struct CanvasCtx {
    /* 0x00 */ u32 head;
    /* 0x04 */ s32 light_list;
    /* 0x08 */ u32 layer_head;
    /* 0x0c */ s32 layer_rec_ptr;
    /* 0x10 */ u16 width;
    /* 0x12 */ u16 height;
    /* 0x14 */ s16 half_width;
    /* 0x16 */ s16 half_height;
    /* 0x18 */ f32 fov;
    /* 0x1c */ f32 near_z;
    /* 0x20 */ f32 far_z;
    /* 0x24 */ u8 mtx[0x9C];
} CanvasCtx;
typedef union {
    struct {
        u32 dl_cmd_word_u32;
        u32 vertex_slots_word_u32;
    } words;
    u32 raw[2];
    u8 force_bytes[8];
} GfxThreadEntryLoop5;
typedef struct {
    u8 b[4];
} Unaligned4;
typedef struct {
    u8 b[8];
} Unaligned8;
typedef struct {
    u16 mat_id;
    u16 inst_idx;
} TriQuadTexMatEntry;
typedef struct {
    s16 tex_u;
    s16 tex_v;
} UvPair;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;
typedef struct {
    s8 x;
    s8 y;
    s8 z;
} TriQuadVec3b;
typedef struct {
    u32 next;
    u32 prev;
} DisplayListChunkThreadEntryLoop5;
typedef struct LightRecord {
    u8 bytes[24];
} LightRecord;
typedef struct LightNode {
    u32 next;
} LightNode;
typedef struct RspLightSource {
    u32 next;
    u8 enabled;
    u8 pad_5[0x0F];
    f32 dir[3];
    f32 col[3];
    u8 pad_2c[0x08];
    f32 prim_dir[3];
    f32 sec_dir[3];
    f32 atten_range;
} RspLightSource;
typedef union {
    struct {
        s16 prim_dir_x, prim_dir_y, prim_dir_z, reserved6;
        s16 dx, dy, dz, reservedE;
        u8 red, green, blue, type;
        u32 atten;
    } l;
    u32 raw[6];
} LightPack;
typedef struct TexMatEntryBucketDlEmit {
    u16 flags;
    u16 mat_id;
} TexMatEntryBucketDlEmit;
typedef struct TexMatEntryMaterialStampPairEmit {
    u16 flags;
    u16 mat_id;
} TexMatEntryMaterialStampPairEmit;
typedef struct TexMatEntryThreadEntryLoop6
{
    u16 flags;
    u16 mat_id;
} TexMatEntryThreadEntryLoop6;
typedef struct StampNodeThreadEntryLoop6
{
    u32 next;
    union
    {
        struct
        {
            u16 x;
            u16 y;
        } pos;
        u32 xy;
    } u;
} StampNodeThreadEntryLoop6;
typedef struct StampLink {
    u32 next;
    u32 rec;
} StampLink;
typedef struct TexMatEntryStampBucketWriter {
    u16 flags;
    u16 mat_id;
} TexMatEntryStampBucketWriter;
typedef struct StampBucketTbl {
    u32 heads;
    u32 tags;
} StampBucketTbl;
typedef struct StampLinkTileStreamEmit
{
    u32 next;
    u32 rec;
} StampLinkTileStreamEmit;
typedef struct TexMatEntryTileStreamEmit
{
    u16 flags;
    u16 mat_id;
} TexMatEntryTileStreamEmit;
typedef struct StampBucketTblTileStreamEmit
{
    u32 heads;
    u32 tags;
} StampBucketTblTileStreamEmit;
typedef struct {
    f32 matrix[3][3];
    f32 pos[3];
} Transform;
typedef struct 
{
    u16 flags;
    u16 mat_id;
} TexMatEntryBucketRecordEmit;
typedef struct 
{
  u8 b[8];
} VtxBytes;
typedef struct 
{
    f32 width;
    f32 height;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u16 mat_idx;
    u16 flags;
    VtxBytes vtx;
} SpriteRec;
typedef struct StampLinkBucketRecordEmit
{
    u32 next;
    u32 rec;
} StampLinkBucketRecordEmit;
typedef struct 
{
    u32 heads;
    u32 tags;
} StampBucketTblBucketRecordEmit;
typedef struct VtxPos {
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad;
} VtxPos;
typedef struct TexMatRec {
    f32 width;
    f32 height;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u16 texmat_idx;
    u16 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad16;
    s16 dir_x;
    s16 dir_y;
    s16 dir_z;
    s16 pad1E;
    f32 angle_deg;
    s16 pivot_x;
    s16 pivot_y;
} TexMatRec;
typedef struct TexMatEntryTexmatCellConsumer {
    u16 flags;
    u16 mat_id;
} TexMatEntryTexmatCellConsumer;
typedef struct SpriteChainMtxF {
    f32 m[4][4];
} SpriteChainMtxF;
typedef struct {
    u16 flags;
    u16 mat_id;
} SpriteChainTexMat;
typedef struct 
{
    u16 flags;
    u16 mat_id;
} HobTexMatEntry;
typedef struct 
{
    u32 flags;
    u8 width;
    u8 height;
    u8 pad6[0x22];
} HobTexInstRec;
#ifdef PC_PORT
/* PC_PORT: rsp_matrix_pack() packs (hi16<<16)|lo16 words in host little-endian
 * order, placing m00_int/m00_frac at +0x02/+0x22 and m11_int/m11_frac at
 * +0x08/+0x28; big-endian N64 reads them directly at +0x00/+0x0A/+0x20/+0x2A. */
typedef struct 
{
    u16 pad0;
    u16 m00_int;
    u8 pad4[4];
    u16 m11_int;
    u8 padA[0x18];
    u16 m00_frac;
    u8 pad24[4];
    u16 m11_frac;
} HobProjMtx;
#else
typedef struct 
{
    u16 m00_int;
    u8 pad2[8];
    u16 m11_int;
    u8 padC[0x14];
    u16 m00_frac;
    u8 pad22[8];
    u16 m11_frac;
} HobProjMtx;
#endif
typedef struct HobTriNode
{
    u32 prim_flags;
    u32 pad4;
    F5Ptr32 next;
    u32 vtx_seg_addr;
    u32 tex_seg_a;
    u32 tex_seg_b;
    u8 tri_data[1];
} HobTriNode;
typedef struct 
{
    u8 pad0[8];
    u32 flags;
    u8 padC[0x14];
    union {
        F5Ptr32 v;
        F5Ptr32 m;
    } model_u;
    u32 moveword_arg;
    u8 pad28[8];
    s32 last_frame;
    u8 pad34[8];
    F5Ptr32 dl_head;
    F5Ptr32 pool_a_head;
} HobBuilderObj;
typedef struct HobEmitModel
{
    union
    {
        u32 flags;
        struct
        {
#ifdef PC_PORT
            u16 tri_param;
            u16 flags_hi;
#else
            u16 flags_hi;
            u16 tri_param;
#endif
        } h;
    } u0;
    u16 mat_idx;
    u16 batch_count_bits;
    f32 scale_x;
    f32 scale_y;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u32 norm_addr;
    u32 attr_addr;
    u16 norm_count;
    u16 attr_count;
    f32 offset_x;
    f32 offset_y;
    F5Ptr32 tri_list_head;
    f32 z_scale;
    u16 tri_param_a;
    u16 tri_param_b;
    u16 tri_param_c;
    u16 pad36;
    u8 aux_buf_a[0x10];
    u8 aux_buf_b[0x10];
    u32 vtx_addr;
    union
    {
        s32 vtx_count;
        struct
        {
#ifdef PC_PORT
            u8 vtx_count_byte;
            u8 pad5C[3];
#else
            u8 pad5C[3];
            u8 vtx_count_byte;
#endif
        } b;
    } u5C;
} HobEmitModel;
typedef struct Vtx8 {
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad;
} Vtx8;
typedef union DlChunkPtrU_anb {
    F5Ptr32 p;
    u32 u;
} DlChunkPtrU_anb;
typedef union GfxPtrU_anb {
    F5Ptr32 p;
    u32 u;
} GfxPtrU_anb;
typedef struct TexMatEntryActorNodeBuilder {
    u16 flags;
    u16 inst_idx;
} TexMatEntryActorNodeBuilder;
typedef struct EmitRecordFlagsView {
    u8 _pad[8];
    s32 render_flags;
} EmitRecordFlagsView;
typedef struct DlArenaGfx {
    u32 w0;
    u32 w1;
} DlArenaGfx;
typedef struct DlArenaChunk {
    u32 next;
    u32 prev;
    DlArenaGfx cmds[32];
} DlArenaChunk;
typedef struct FreeNode {
    F5Ptr32 next;
    F5Ptr32 prev;
} FreeNode;
typedef struct Raw8 {
    u8 b[8];
} Raw8;
typedef struct LightPool {
    u32 ptr;
    s32 count;
} LightPool;
typedef struct ViStampPair {
    s32 prev;
    s32 delta;
} ViStampPair;
typedef struct DlStreamState {
    u32 ptr;
    s32 rem;
    u32 total;
    u32 stage_buf;
    s32 stage_len;
    u8 mode;
} DlStreamState;
typedef struct VtxHashEntry {
    u16 idx;
    u16 gen;
} VtxHashEntry;
typedef struct SegBuckets {
    u32 opaque[64];
    u32 xlu[32];
} SegBuckets;
typedef struct Mtx4x4 {
    f32 matrix[4][4];
} Mtx4x4;
typedef struct DrawNode {
    u32 next;
    u32 dl;
} DrawNode;
typedef struct {
    s32 next;
    s32 prev;
    s32 data;
    s32 flags;
} LinkEntry;
typedef struct LinkNode {
    u32 next;
    LinkEntry entry;
} LinkNode;
typedef struct InflightDlBatch {
    u32 next;
    u32 count;
    u32 list_a[64];
    u32 list_b[64];
} InflightDlBatch;
typedef struct DescChunk
{
    u32 next;
    u32 count;
    u32 head_a_words[64];
    u32 head_b_words[64];
} DescChunk;
typedef struct DlChunkChain {
    F5_PTR_CELL(DisplayListChunk) head;
    F5_PTR_CELL(DisplayListChunk) tail;
    F5_PTR_CELL(Gfx) cur;
} DlChunkChain;
typedef struct SegRecordSrc {
    u8 pad_0[0x34];
    u32 dl_start_addr;
} SegRecordSrc;

extern u32 os_running_thread;
extern u32 g_dl_parity_chunk_heads[2];
extern u32 g_dl_lane_head_ptr_slots[2];
extern u32 dl_parity_pool_a_head_ptrs[2];
extern u32 dl_parity_pool_b_head_ptrs[2];
extern u32 dl_lane_a_chunk_head_ptrs[];
extern u32 dl_lane_b_chunk_head_ptrs[];
extern u32 g_dl_lane_tail_ptr_slots[2];
extern s32 g_dl_parity_chunk_tails;
extern ColdTblState coldtbl_ptr;
extern u32 g_dl_pool_a_lane_tail_ptr_slots[];
extern s32 g_dl_parity_pool_a_tails;
extern u32 dl_mutex_owner_tcb_w;
extern u8 dl_mutex_recursion_count;
extern u8 resource_mgr_port;
extern s32 dl_free_chunk_count_w;
extern F5Ptr32 dl_arena_freelist_pp;
extern u32 inflight_rec_list_head_pp;
extern u32 inflight_rec_list_tail_pp;
extern DlPrimCursor dl_cmd_cursor_b_pp;
extern u16 vtx_cache_gen_w;
extern u32 tex_hash_tbl_pp;
extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern u32 ushort_tbl_p;
extern s16 rec_edge_lo_a;
extern s16 rec_span_lo_b;
extern s16 rec_edge_hi_a;
extern s16 rec_span_hi_b;
extern F5_PTR_CELL(Gfx) dl_write_cursor_ptr;
extern u16 g_dl_fb_patch_cmd_count;
extern u32 g_dl_fb_patch_cmd_ptrs[];
extern u32 rect_supply_tbl_pp;
extern u32 dl_cursor_snapshot;
extern u32 g_dl_child_link_bufs[2];
extern u32 child_link_cursor;
extern u32 ring_write_cursor;
extern s32 child_link_ring_count;
extern s16 dl_segment_count;
extern s16 stamp_index;
extern u16 g_dl_renderer_table_cursor;
extern s16 child_link_frame_count;
extern s16 frame_seg_counter;
extern u16 g_dl_segment_stack_count;
extern RingCounter g_dl_xform_rec_counter;
extern s16 g_dl_saved_xform_parent;
extern s16 te4_state_cell_p;
extern LightPool tier0_bucket_ptr;
extern u32 dl_cursor_snapshot_w;
extern u32 dl_frame_consume_ptr_value[];
extern u32 mtx_slot_cache_a_w;
extern u32 mtx_slot_cache_b_w;
extern DlSegSpan dl_seg_record_table[];
extern DlSegRec g_dl_seg_records[];
extern u32 dl_renderer_table[];
extern s16 rsp_current_matrix_coeff_words[3];
extern u32 g_dl_default_scissor_rect;
extern s32 present_barrier_and_frame_record_drain_msgq;
extern s32 present_barrier_msgq;
extern FrameRecTbl vi_frame_record_table;
extern u32 scene_seal_handle_p;
extern volatile u8 g_vi_reset_halt_flag;
extern u8 g_dl_vtx_hash_gc_cursor;
extern u8 scene_node_meshpart_xform_ptr_value[F5_MTX_BYTES];
extern F5_PTR_CELL(MeshPart) te4_cursor;
extern F5_PTR_CELL(u8) xform_rec_array_base_pp;
extern u32 g_dl_cur_rsp_mtx_ptr;
extern u32 g_dl_parent_rsp_mtx_ptr;
extern f32 g_dl_viewport_width_f;
extern f32 lvlscene_divisor_f;
extern u16 g_dl_viewport_width;
extern u16 g_dl_viewport_height;
extern u32 dl_segment_addr_stack[];
extern s16 g_dl_rsp_param_vec3_s16[3];
extern f32 g_dl_cam_near_z;
extern f32 g_dl_cam_far_z;
extern u32 g_dl_segment_light_list;
extern f32 g_dl_persp_z_coef;
extern f32 g_dl_persp_z_bias;
extern VpStruct g_dl_viewport;
extern u32 bucket_ring_cursor;
extern u32 packed_proj_mtx_handle_w;
extern ViStampPair g_vi_prev_timestamp;
extern DlStreamState dl_chunk_cursor_p;
extern VtxHashEntry dl_vertex_slot_hash_hash_entries[];
extern SegBuckets g_dl_seg_buckets[];
extern Mtx4x4 matrix_scale_diagonal_block;
extern DrawNode g_dl_xlu_sprite_draw_nodes[];
extern LinkNode child_link_walk_entries[];
extern u32 g_vi_retrace_timestamp;
extern u32 g_vi_ticks_per_frame;
extern DlCmdState dl_cmd_state_block;
extern u32 texmat_table;
extern s32 dl_arena_owner;
extern u32 inst_rec_tbl;
extern u16 g_dl_prim_depth_z;
extern u32 render_state_operand_sel_tbl_a[];
extern u32 render_state_operand_sel_tbl_b[];
extern u8 tex_state_id_edc;
extern s8 g_dl_tex_cur_fmt;
extern u8 g_dl_modrgba_reset_latch;
extern u8 dl_tex_blend_mode;
extern u8 g_dl_stamp_gen_tag;
extern F5_PTR_CELL(u8) stamp_table_heads_ptr[];
extern s32 g_dl_prim_depth_word;
extern u32 stamp_table_heads[];
extern s32 stamp_tag_cursor_a;
extern s32 stamp_tag_cursor_b;
extern u32 emit_base_statics_ptr_w;
extern u32 dl_renderer_table_second[];
extern u32 dl_renderer_table_first[];
extern s32 commit_generation_counter;
extern u8 resource_mgr_msgq_buf[];
extern u32 vi_latch_cfg_entries[];
extern s32 g_dl_emit_stat_count;
extern u16 tex_hash_table_byte_size;
extern s32 g_vi_coldtbl_work_buf_ptr;
extern unsigned char g_heap_tertiary_inhibit_flag;
extern unsigned char g_coldtbl_tex_state_alt_flag;
extern unsigned char g_coldtbl_clear_pass_en;
extern unsigned char dl_append_rect_arg_b;
extern unsigned char dl_append_rect_arg_a;
extern s32 render_state_cmd_operand_a;
extern s32 render_state_cmd_operand_b;
extern u32 g_vi_frame_delta_ticks;
extern F5_RET_ABI(f32, s32) g_dl_tex_coord_scale;
extern u8 g_dl_othermode_sel_flag;
extern u8 g_profiler_rdp_enabled;

extern u8 resolve_tex_hash_keys_to_slot_indices(u8 *dst, u16 *src, u8 count);
extern void bump_vertex_cache_generation(void);
extern void dl_chunk_arena_init(DlArenaChunk *base, u32 bytes);
extern void reset_inflight_record_list(void);
extern f32 clamp_perspective_z_to_ndc(f32 perspZValue);
extern s32 quantize_perspective_z_to_depth16(f32 perspZFloat);
extern void quantize_perspective_z_return_tail(void);
extern void tex_hash_table_alloc_and_reset(s32 size);
extern void advance_vertex_hash_cursor_and_clear_slot_gen(void);
extern void dl_prim_flush_then_group_open_vertex_hash_reserve(u32 forwardedArg1,u32 forwardedArg2,u32 forwardedArg3);
extern void emit_dl_link_command_and_bump_vtx_gen(void);
extern void stamp_index_reset(void);
extern void pack_color_from_s8_triplet(s8 *dst, s8 *src, u8 a);
extern void pack_color_from_u16_triplet(s8 *dst, u16 *src, u8 a);
extern void pack_color_from_f32_triplet(s8 *dst, f32 *src, u8 a);
extern void thng_record_builder_dispatch(s32 builderCtxPtrWord, HobNode *thingRec, s32 tileEmitExtraArgWord);
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern void coldtbl_reclaim_one(void);
extern void heap_free(void *);
extern void coldtbl_instance_row_flush(u8 *);
extern void c_memcpy(void *, void *, s32);
extern void mem_zero_dcache();
extern void coldtbl_age_pump(void);
extern void present_head_barrier(void);
extern void frame_record_table_scan(u8);
extern void dc0_lock_round(void);
extern void vi_mutex_acquire(void);
extern void sync_release_pair_post_b(void);
extern void mtx_inverse_3x3(void *, void *);
extern void math_scalar_util_3(void *, void *, void *);
extern void rsp_matrix_pack(void *, void *);
extern void perspective_matrix_build(void *mtx, f32 fovy, f32 aspect, f32 near_p, f32 far_p);
extern f32 vi_time_ratio_sample(void);
extern Gfx *rsp_othermode_cond_write(Gfx *, u32, u32, F5_PTR_CELL(Gfx) *);
extern Gfx *dl_instance_material_state_emit(Gfx *, u16, u32, u32, F5_PTR_CELL(Gfx) *, s32);
extern Gfx *rsp_othermode_state_write(Gfx *, u32, u32, F5_PTR_CELL(Gfx) *);
extern f32 vec3_normalize();
extern void math_scalar_util_4();
extern void math_scalar_util_5();
extern f32 three_component_dot_product(F5Vec3fPadded *a, F5Vec3fPadded *b);
extern f32 vec2_cross_product(F5Vec3fPadded *a, F5Vec3fPadded *b);
extern f32 math_sin(f32 x);
extern f32 __cosf(f32 x);
extern void osCreateMesgQueue();
extern void tex_desc_relay(TexRelayArg *texRecordKindWord, s32 texDescWord);
extern void coldtbl_init(u16 n_recs, u16 n_pals, s32 n_nodes);
extern void mix_tweak_word_pair_zero(void);
extern void vi_mode_record_setup(s16, s16, u16, u16, s32, s32, s32, s32, s32, s32, s32, void *, s32, s32);
extern void fb_display_mode_reinit_cycle(void);
extern void heap_tertiary_region_ptr_zero(void);
extern f32 matrix_identity_init();
extern GfxDlFrameSeal *prof_draw(GfxDlFrameSeal *, u16, u16);
extern GfxDlFrameSeal *debug_font_dl_flush(GfxDlFrameSeal *);
extern void osDpGetCounters(u32 *);
extern void osDpSetStatus(u32);
extern void prof_add_time(u8, u32);
extern u32 read_and_clear_rsp_dmem_word_5bc(void);
extern void debug_font_init(void);
void dl_record_subwalk(s32 rec_idx, u8 *state_a, u8 *state_b, u8 *state_c);
void matrix_invert_scale_rsp_pack(XformPart *part, Mtx4x3 *parent_mtx, void *parent_rsp, Mtx4x3 *local_mtx, void *local_rsp);
Gfx *dl_scissor_state_cmd_emit(Gfx *cur, f32 *rect);
void rsp_light_record_pack(void *pLightPack_v, void *pLightSrc_v, u8 packDirFlagByte);
void sprite_render_dispatch(SpriteListRec *ctx, u8 is_hi);
void dl_quad_emit(s16 x0, s16 y0, s16 x1, s16 y1, f32 sx, f32 sy, s32 flags);
u32 stamp_tag_sweep(void);
void thng_build_dispatch(u32 ctxHandleWord, HobNode *thngRec);
void child_link_walk(HobNode *pChildObj, Gfx *linkValuePtr, void *pTransform_v, u8 condFlagByte, void *entryFieldCPtr);
void bucket_record_emit(u32 emitFlagsWord, HobNode *obj);
Gfx *texmat_cell_consumer(Gfx *dl, TexMatRec *rec, void *mtx);
void walk_sprite_rec_chain(HobNode *obj, SpriteChainMtxF *mtx, u8 *pOutFlag2Byte, u8 *pOutFlag3Byte, u8 *pOutFlag4Byte, u8 *pOutFlag5Byte, u16 *pOutMinIdxWord, u16 *pOutMaxIdxWord);
void hob_model_dl_emit(u32 pTransform, HobBuilderObj *obj);
void actor_node_builder(void *walkCtxPtr, HobNode *pActorNode);
void dl_color_bytes_store(u8 red, u8 green, u8 blue);
Gfx *seal_tail_consumer(Gfx *dlEmitChanArg, MeshDesc *sealArgPtrArg);
void *othermode_flag22e_assign_wrapper(void *dlCur, void *meshDesc, F5_PTR_CELL(void) *dlWatermark);
void dl_seg_record_append(SegRecordSrc *rec);
void xform_rec_vec3_transform(LightXformRec *xformRec, f32 *srcVec, f32 *dstVec);

void dl_parity_buffer_set_activate(void) {
    s32 paritySlotIdx;

    paritySlotIdx = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    g_dl_lane_head_ptr_slots[paritySlotIdx] = (s32) &g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity];
    dl_lane_a_chunk_head_ptrs[paritySlotIdx] = (s32) &dl_parity_pool_a_head_ptrs[coldtbl_ptr.dl_parity];
    dl_lane_b_chunk_head_ptrs[paritySlotIdx] = (s32) &dl_parity_pool_b_head_ptrs[coldtbl_ptr.dl_parity];
    g_dl_lane_tail_ptr_slots[paritySlotIdx] = (s32) &(&g_dl_parity_chunk_tails)[coldtbl_ptr.dl_parity];
    g_dl_pool_a_lane_tail_ptr_slots[paritySlotIdx] = (s32) &(&g_dl_parity_pool_a_tails)[coldtbl_ptr.dl_parity];
}

static __inline__ void dl_freelist_prepend_chain(DisplayListChunk *head) {
    if (head != 0) {
        DisplayListChunk *tail = head;
        s32 cnt = 1;
        while (tail->next != (F5Ptr32)0) {
            tail = F5_PTR(DisplayListChunk, tail->next);
            cnt++;
        }
        tail->next = dl_arena_freelist_pp;
        if (dl_arena_freelist_pp != (F5Ptr32)0) {
            F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->prev = (F5Ptr32)(u32)tail;
        }
        dl_arena_freelist_pp = (F5Ptr32)(u32)head;
        head->prev = (F5Ptr32)0;
        dl_free_chunk_count_w += cnt;
    }
}

void cblift_guarded_deref_host(void) {
    u8 p;
    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || ++dl_mutex_recursion_count == 1) {
        osRecvMesg(&resource_mgr_port, 0, 1);
        dl_mutex_recursion_count = 1;
        dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
    }
    dl_freelist_prepend_chain((DisplayListChunk *)g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity]);
    dl_freelist_prepend_chain((DisplayListChunk *)dl_parity_pool_a_head_ptrs[coldtbl_ptr.dl_parity]);
    dl_freelist_prepend_chain((DisplayListChunk *)dl_parity_pool_b_head_ptrs[coldtbl_ptr.dl_parity]);
    p = coldtbl_ptr.dl_parity;
    g_dl_parity_chunk_heads[p] = dl_parity_pool_a_head_ptrs[p] = dl_parity_pool_b_head_ptrs[p] = 0;
    dl_parity_buffer_set_activate();
    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || --dl_mutex_recursion_count == 0) {
        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
        dl_mutex_owner_tcb_w = 0;
        __sync_synchronize();
        osSendMesg(&resource_mgr_port, 0, 0);
    }
}

DisplayListChunk *dl_chunk_pop(void) {
    DisplayListChunk *c;

    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || ++dl_mutex_recursion_count == 1) {
        osRecvMesg(&resource_mgr_port, 0, 1);
        dl_mutex_recursion_count = 1;
        dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
    }
    c = F5_PTR(DisplayListChunk, dl_arena_freelist_pp);
    if (c == 0) {
        coldtbl_reclaim_one();
        c = F5_PTR(DisplayListChunk, dl_arena_freelist_pp);
    }
    if (c == 0) c = F5_PTR(DisplayListChunk, 0x80000000u); /* [pc_port H12] */
    dl_arena_freelist_pp = F5_PTR(DisplayListChunk, dl_arena_freelist_pp ? dl_arena_freelist_pp : 0x80000000u)->next;
    if (dl_arena_freelist_pp != (F5Ptr32)0) {
        F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->prev = (F5Ptr32)0;
    }
    dl_free_chunk_count_w--;
    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || --dl_mutex_recursion_count == 0) {
        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
        dl_mutex_owner_tcb_w = 0;
        __sync_synchronize();
        osSendMesg(&resource_mgr_port, 0, 0);
    }
    return c;
}

static __inline__ void dl_inflight_freelist_prepend_chain(DisplayListChunk *head) {
    if (head != 0) {
        DisplayListChunk *tail = head;
        s32 cnt = 1;
        while (tail->next != (F5Ptr32)0) {
            tail = F5_PTR(DisplayListChunk, tail->next);
            cnt++;
        }
        tail->next = dl_arena_freelist_pp;
        if (dl_arena_freelist_pp != (F5Ptr32)0) {
            F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->prev = (F5Ptr32)(u32)tail;
        }
        dl_free_chunk_count_w += cnt;
        dl_arena_freelist_pp = (F5Ptr32)(u32)head;
        head->prev = (F5Ptr32)0;
    }
}

void dl_inflight_batch_freelist_drain(void) {
    InflightDlBatch *rec = (InflightDlBatch *)inflight_rec_list_head_pp;
    if (rec != 0) {
        if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || ++dl_mutex_recursion_count == 1) {
            osRecvMesg(&resource_mgr_port, 0, 1);
            dl_mutex_recursion_count = 1;
            dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
        }
        while (rec != 0) {
            u32 i;
            for (i = 0; i < rec->count; i++) {
                dl_inflight_freelist_prepend_chain(F5_PTR(DisplayListChunk, rec->list_a[i]));
                dl_inflight_freelist_prepend_chain(F5_PTR(DisplayListChunk, rec->list_b[i]));
            }
            {
                InflightDlBatch *next = F5_PTR(InflightDlBatch, rec->next);
                heap_free(rec);
                rec = next;
            }
        }
        if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || --dl_mutex_recursion_count == 0) {
            dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
            dl_mutex_owner_tcb_w = 0;
            __sync_synchronize();
            osSendMesg(&resource_mgr_port, 0, 0);
        }
        inflight_rec_list_tail_pp = 0;
        inflight_rec_list_head_pp = 0;
    }
}

void desc_chunk_list_append(HobNode *descItemPtr)
{
        extern void * heap_alloc(u32, u16);

    u32 secondDescWord;
    if (descItemPtr->flags & F5_OBJ_FLAG_CACHED_DL)
    {
        DescChunk *tail;
        u32 idx;
        coldtbl_instance_row_flush(&descItemPtr->u2c.slot.inst_slot_idx);
        descItemPtr->flags &= ~F5_OBJ_FLAG_CACHE_MASK_U;
        if (inflight_rec_list_head_pp == 0)
        {
            DescChunk *c = heap_alloc(F5_DESC_CHUNK_BYTES, 0);
            inflight_rec_list_tail_pp = (u32)c;
            inflight_rec_list_head_pp = (u32)c;
            c->count = 0;
            c->next = 0;
        }
        if (((DescChunk *)inflight_rec_list_tail_pp)->count >= F5_DESC_CHUNK_CAP)
        {
            DescChunk *c = heap_alloc(F5_DESC_CHUNK_BYTES, 0);
            DescChunk *old = (DescChunk *)inflight_rec_list_tail_pp;
            inflight_rec_list_tail_pp = (u32)c;
            c->count = 0;
            old->next = (u32)c;
            c->next = 0;
        }
        tail = (DescChunk *)inflight_rec_list_tail_pp;
        idx = tail->count;
        tail->head_a_words[idx] = descItemPtr->opaque_chunk_head;
        secondDescWord = descItemPtr->xlu_chunk_head;
        tail->count = idx + 1;
        tail->head_b_words[idx] = secondDescWord;
    }
}

Gfx *dl_second_ctx_chunk_append(Gfx *entryGfxPtr) {
    s32 _lane;
    DisplayListChunk *_chunk;
    F5_PTR_CELL(DisplayListChunk) *_slot;
    Gfx *cmds;

    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    _chunk = dl_chunk_pop();
    if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[_lane], DisplayListChunk) == 0) {
        F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[_lane], DisplayListChunk, _chunk);
        _chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_pool_a_lane_tail_ptr_slots[_lane], DisplayListChunk);
        _tail->next = (F5Ptr32)(u32)_chunk;
        _chunk->prev = (F5Ptr32)(u32)_tail;
    }
    cmds = _chunk->cmds;
    dl_chunk_cursor_p.ptr = (u32)cmds;
    _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_pool_a_lane_tail_ptr_slots[_lane];
    _chunk->next = (F5Ptr32)0;
    dl_chunk_cursor_p.rem = F5_DL_STREAM_CHUNK_MAX;
    dl_chunk_cursor_p.stage_len = 0;
    dl_chunk_cursor_p.total = 0;
    F5_PTR_STORE(_slot, DisplayListChunk, _chunk);
    dl_chunk_cursor_p.mode = 0;
    {
        volatile Gfx *_g = (volatile Gfx *)entryGfxPtr;
        entryGfxPtr++;
        _g->words.dl_cmd_word = F5_G_STREAM_DMA_HDR;
        _g->words.dl_arg_word = (u32)(F5_PTR(Gfx, dl_chunk_cursor_p.ptr) - 1);
    }
    return entryGfxPtr;
}

void dl_stream_chunk_copy(void *pChunkData, u32 chunkLenWord, s32 flushModeWord) {
    extern void *heap_alloc(u32, u16);

    s32 len;
    len = (chunkLenWord + 7) & F5_RSP_DMA_ALIGN8_MASK;
    if (flushModeWord == 4) goto do_flush;
    {
        s32 flag = 0;
        if (flushModeWord == 1 || dl_chunk_cursor_p.mode == 1 || (dl_chunk_cursor_p.mode == 3 && flushModeWord == 2)) {
            flag = 1;
        }
        {
            s32 m = (dl_chunk_cursor_p.mode == 1) & (flushModeWord == 1);
            s32 inv = (m == 0);
            if (flag & -inv) goto do_flush;
        }
        if (dl_chunk_cursor_p.stage_buf == 0) {
            dl_chunk_cursor_p.stage_buf = (u32)heap_alloc(F5_DL_STAGE_BUF_SIZE, 0);
        }
        c_memcpy(F5_PTR(u8, dl_chunk_cursor_p.stage_buf) + dl_chunk_cursor_p.stage_len, pChunkData, len);
        dl_chunk_cursor_p.stage_len += len;
        return;
    }
do_flush:
    dl_chunk_cursor_p.total += len;
    dl_chunk_cursor_p.mode = flushModeWord;
    if (dl_chunk_cursor_p.rem == 0) {
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        DisplayListChunk *chunk = dl_chunk_pop();
        F5_PTR_CELL(DisplayListChunk) *slot;
        if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = F5_PTR(DisplayListChunk, *F5_PTR(u32, g_dl_pool_a_lane_tail_ptr_slots[lane]));
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        slot = F5_PTR_LOAD(&g_dl_pool_a_lane_tail_ptr_slots[lane], F5_PTR_CELL(DisplayListChunk));
        dl_chunk_cursor_p.ptr = (u32)chunk->cmds;
        chunk->next = (F5Ptr32)0;
        dl_chunk_cursor_p.rem = F5_DL_STREAM_CHUNK_MAX;
        F5_PTR_STORE(slot, DisplayListChunk, chunk);
    }
    if (dl_chunk_cursor_p.rem - len >= 0) {
        c_memcpy(F5_PTR(u8, dl_chunk_cursor_p.ptr), pChunkData, len);
        dl_chunk_cursor_p.rem -= len;
        dl_chunk_cursor_p.ptr += len;
    } else {
        s32 lane;
        DisplayListChunk *chunk;
        F5_PTR_CELL(DisplayListChunk) *slot;
        s32 r = dl_chunk_cursor_p.rem;
        c_memcpy(F5_PTR(u8, dl_chunk_cursor_p.ptr), pChunkData, r);
        pChunkData = &((u8 *)pChunkData)[dl_chunk_cursor_p.rem];
        len -= dl_chunk_cursor_p.rem;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = F5_PTR(DisplayListChunk, *F5_PTR(u32, g_dl_pool_a_lane_tail_ptr_slots[lane]));
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        slot = F5_PTR_LOAD(&g_dl_pool_a_lane_tail_ptr_slots[lane], F5_PTR_CELL(DisplayListChunk));
        chunk->next = (F5Ptr32)0;
        dl_chunk_cursor_p.ptr = (u32)chunk->cmds;
        F5_PTR_STORE(slot, DisplayListChunk, chunk);
        c_memcpy(chunk->cmds, pChunkData, len);
        dl_chunk_cursor_p.rem = F5_DL_STREAM_CHUNK_MAX - len;
        dl_chunk_cursor_p.ptr += len;
    }
    {
        len = dl_chunk_cursor_p.stage_len;
        if (len != 0) {
            s32 off;
            dl_chunk_cursor_p.stage_len = 0;
            off = 0;
            if (len > 0) {
                do {
                    s32 chunk_sz = (len <= F5_DL_STREAM_CHUNK_MAX) ? len : F5_DL_STREAM_CHUNK_MAX;
                    dl_stream_chunk_copy(F5_PTR(u8, dl_chunk_cursor_p.stage_buf) + off, chunk_sz, 4);
                    len -= chunk_sz;
                    off += chunk_sz;
                    dl_chunk_cursor_p.mode = flushModeWord;
                } while (len > 0);
            }
            heap_free(F5_PTR(void, dl_chunk_cursor_p.stage_buf));
            dl_chunk_cursor_p.stage_buf = 0;
        }
    }
}

#define DL_CHECK_WM(cur, wm) \
    if ((cur) >= *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_CELL(DisplayListChunk) *_slot; \
        (cur)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[_lane]; \
        (cur) = _chunk->cmds; \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, _chunk->cmds + 31); \
        F5_PTR_STORE(_slot, DisplayListChunk, _chunk); \
    }
Gfx *dl_group_open_vertex_hash_reserve(Gfx *pGfxCur, HobNode *pDispObj, F5_PTR_CELL(Gfx) *ppGfxWatermark) {
    if (pDispObj->flags & F5_OBJ_FLAG_COMPACT_VTX) {
        dl_cmd_cursor_b_pp.stride_half = 1;
    } else {
        dl_cmd_cursor_b_pp.stride_half = 0;
    }
    DL_CHECK_WM(pGfxCur, ppGfxWatermark);
    F5_PTR_STORE(&dl_cmd_cursor_b_pp.group_gfx, Gfx, pGfxCur);
    pGfxCur++;
    if (pDispObj->render_flags & F5_RFLAG_LIT_STAMP_MASK) {
        DL_CHECK_WM(pGfxCur, ppGfxWatermark);
        dl_cmd_cursor_b_pp.tail_gfx =(u32)( pGfxCur);
        pGfxCur++;
        dl_cmd_cursor_b_pp.vtx_slot_mask = 0;
        dl_cmd_cursor_b_pp.has_tail = 1;
    } else {
        dl_cmd_cursor_b_pp.has_tail = 0;
    }
    dl_cmd_cursor_b_pp.vtx_count = 0;
    dl_cmd_cursor_b_pp.vtx_base =(u32)( dl_cmd_cursor_b_pp.vtx_buf);
    return pGfxCur;
}

void dl_prim_group_flush(void) {
    s32 stride = 8;

    if (dl_cmd_cursor_b_pp.stride_half != 0) {
        stride = 2;
    }
    dl_stream_chunk_copy((void *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base), stride * dl_cmd_cursor_b_pp.vtx_count, 1);
    {
        u32 n = (((dl_cmd_cursor_b_pp.vtx_count * (dl_cmd_cursor_b_pp.stride_half ? 2 : 8)) + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
        Gfx *_g = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
        _g->words.dl_cmd_word = (F5_G_DMA_VTX_BASE | ((dl_cmd_cursor_b_pp.stride_half & 3) << 22)) |
                 ((dl_cmd_cursor_b_pp.vtx_count * (dl_cmd_cursor_b_pp.stride_half ? 2 : 8)) ? (n & F5_RSP_DMA_LEN_MASK) : 0);
        _g->words.dl_arg_word = (u32)dl_cmd_cursor_b_pp.vtx_count << 24;
    }
    if (dl_cmd_cursor_b_pp.has_tail != 0) {
        Gfx *tail = F5_PTR_LOAD(&dl_cmd_cursor_b_pp.tail_gfx, Gfx);
        tail->words.dl_cmd_word = (dl_cmd_cursor_b_pp.vtx_slot_mask & F5_U16_MASK_U) | F5_G_TRI_BATCH;
        tail->words.dl_arg_word = (dl_cmd_cursor_b_pp.vtx_slot_mask & F5_U16_HI_MASK_U) | F5_VTX_BATCH_TAG;
    }
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}

Gfx *dl_vertex_slot_hash_lookup(Gfx *pGfxCur, Vtx **pOutVtxPtrArr, u8 *pOutSlotIdxArr, u8 vertCountWord, u16 *pVertIdxArr, HobNode *pDispObj, F5_PTR_CELL(Gfx) *ppGfxEnd)
{
    u8 buf[64];
    u8 *bp = buf;
    u32 i;
    u8 k;
    u32 miss_cnt = 0;
    for (i = 0; i < vertCountWord; i++)
    {
        u16 idx = pVertIdxArr[i] & F5_VTX_IDX_MASK;
        u8 slot = ((u8 *)tex_hash_tbl_pp)[idx];
        if ((dl_vertex_slot_hash_hash_entries[slot].gen == vtx_cache_gen_w) && (dl_vertex_slot_hash_hash_entries[slot].idx == idx))
        {
            bp[i] = slot;
        }
        else
        {
            bp[i] = INVALID_IDX_U8;
            miss_cnt++;
        }
    }

    if (((u8) miss_cnt) != 0)
    {
        s32 flushed;
        if ((32 - dl_cmd_cursor_b_pp.vtx_count) < ((u8) miss_cnt))
        {
            dl_prim_group_flush();
            pGfxCur = dl_group_open_vertex_hash_reserve(pGfxCur, pDispObj, ppGfxEnd);
            if (!(pDispObj->flags & F5_OBJ_FLAG_STATIC_DL))
            {
                pGfxCur = othermode_flag22e_assign_wrapper(pGfxCur, pDispObj, ppGfxEnd);
            }
            flushed = 1;
        } else {
            flushed = 0;
        }
        for (k = 0; k < vertCountWord; k++)
        {
            if ((buf[k] == INVALID_IDX_U8) || flushed)
            {
                u16 *ep = &pVertIdxArr[k];
                u16 idx = *ep & F5_VTX_IDX_MASK;
                u8 s = dl_cmd_cursor_b_pp.vtx_count;
                ((u8 *)tex_hash_tbl_pp)[idx] = s;
                dl_vertex_slot_hash_hash_entries[s].idx = idx;
                dl_vertex_slot_hash_hash_entries[s].gen = vtx_cache_gen_w;
                pOutVtxPtrArr[k] = &F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base)[s];
                pOutSlotIdxArr[k] = s;
                if (*ep & F5_VTX_IDX_STAMP_BIT)
                {
                    dl_cmd_cursor_b_pp.vtx_slot_mask |= 1 << dl_cmd_cursor_b_pp.vtx_count;
                }
                dl_cmd_cursor_b_pp.vtx_count++;
            }
            else
            {
                pOutSlotIdxArr[k] = buf[k];
                pOutVtxPtrArr[k] = &F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base)[buf[k]];
            }
        }

    }
    else
    {
        for (k = 0; k < vertCountWord; k++)
        {
            pOutSlotIdxArr[k] = buf[k];
            pOutVtxPtrArr[k] = &F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base)[buf[k]];
        }

    }
    return pGfxCur;
}

Gfx *dl_group_open_both_ctx(Gfx *pGfxCur) {
    s32 lane;
    DisplayListChunk *chunk;
    F5_PTR_CELL(DisplayListChunk) *slot;

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
    DL_CHECK_WM(pGfxCur, wm);
    }
    F5_PTR_STORE(&dl_cmd_cursor_b_pp.group_gfx, Gfx, pGfxCur);
    pGfxCur++;
    dl_cmd_cursor_b_pp.vtx_count = 0;
    dl_cmd_cursor_b_pp.has_tail = 0;

    lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    chunk = dl_chunk_pop();
    if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk) == 0) {
        F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_pool_a_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_pool_a_lane_tail_ptr_slots[lane];
    chunk->next = (F5Ptr32)0;
    {
        Gfx *p = chunk->cmds;
        dl_cmd_cursor_b_pp.vtx_base =(u32)( p);
    }
    F5_PTR_STORE(slot, DisplayListChunk, chunk);
    return pGfxCur;
}

#define DL_CHECK_N(n) \
    { \
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + (n) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
            Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx); \
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
            s32 _lane; \
            DisplayListChunk *_chunk; \
            _cur->words.dl_cmd_word = F5_G_CHUNK_LINK; \
            _cur->words.dl_arg_word = 0; \
            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
            _chunk = dl_chunk_pop(); \
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
                _chunk->prev = (F5Ptr32)0; \
            } else { \
                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx); \
                _tail->next = (F5Ptr32)(u32)_chunk; \
                _chunk->prev = (F5Ptr32)(u32)_tail; \
            } \
            _chunk->next = (F5Ptr32)0; \
            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]); \
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *)_chunk); \
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds); \
        } \
    }
#define PACK_RGBA5551(r, g, b) \
    ((((r) << 8) & F5_RGBA5551_R_MASK) | (((g) << 3) & F5_RGBA5551_G_MASK) | (((b) >> 2) & F5_RGBA5551_B_MASK))
void dl_cmd_append(u8 do_pass1, u8 do_pass0) {
    RectCmd fallback[5];
    s32 custom_color;
    s32 pass;
    RectCmd *cmds;

    cmds = (RectCmd *)ushort_tbl_p;
    if (cmds == 0) {
        cmds = fallback;
        fallback[0].flags = 0x83;
        fallback[0].x0 = rec_edge_lo_a;
        fallback[0].y0 = rec_span_lo_b;
        fallback[0].x1 = rec_edge_hi_a;
        fallback[0].y1 = rec_span_hi_b;
    }

    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_RDPPIPESYNC;
        p->words.dl_arg_word = 0;
    }
    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_OTHERMODE_RENDER;
        p->words.dl_arg_word = F5_G_RM_FILL_MODE;
    }
    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_OTHERMODE_CYCLE;
        p->words.dl_arg_word = F5_G_CYCLE_FILL;
    }

    custom_color = 0;
    for (pass = 0; pass < 2; pass++) {
        RectCmd *cmd = cmds;
        if (pass == 0) {
            if (do_pass0 == 0) {
                continue;
            }
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_SETCIMG_RGBA16 | ((coldtbl_ptr.w - 1) & F5_G_COORD_12BIT_MASK);
                p->words.dl_arg_word = coldtbl_ptr.seg_base;
            }
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = G_SETFILLCOLOR;
                p->words.dl_arg_word = F5_G_FILL_ZBUF_CLEAR;
            }
        } else {
            if (do_pass1 == 0) {
                continue;
            }
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = G_RDPPIPESYNC;
                p->words.dl_arg_word = 0;
            }
            DL_CHECK_N(0);
            g_dl_fb_patch_cmd_ptrs[g_dl_fb_patch_cmd_count++] = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_SETCIMG_RGBA16 | ((coldtbl_ptr.w - 1) & F5_G_COORD_12BIT_MASK);
                p->words.dl_arg_word = 0;
            }
            if (!(cmds->flags & 4)) {
                u32 c;
                DL_CHECK_N(0);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = G_SETFILLCOLOR;
                    c = PACK_RGBA5551(coldtbl_ptr.fill_r, coldtbl_ptr.fill_g, coldtbl_ptr.fill_b);
                    p->words.dl_arg_word = ((c | 1) << 16) | (c | 1);
                }
            }
        }

        for (;; cmd++) {
            if ((cmd->flags >> pass) & 1) {
                u16 x0, y0, x1, y1;
                if (pass == 1) {
                    if (cmd->flags & 4) {
                        u32 c;
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETFILLCOLOR;
                            custom_color = 1;
                            c = PACK_RGBA5551(cmd->r, cmd->g, cmd->b);
                            p->words.dl_arg_word = ((c | 1) << 16) | (c | 1);
                        }
                    } else if (custom_color != 0) {
                        u32 c;
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETFILLCOLOR;
                            custom_color = 0;
                            c = PACK_RGBA5551(coldtbl_ptr.fill_r, coldtbl_ptr.fill_g, coldtbl_ptr.fill_b);
                            p->words.dl_arg_word = ((c | 1) << 16) | (c | 1);
                        }
                    }
                }
                x0 = (rec_edge_lo_a < cmd->x0) ? cmd->x0 : rec_edge_lo_a;
                y0 = (rec_span_lo_b < cmd->y0) ? cmd->y0 : rec_span_lo_b;
                x1 = (cmd->x1 < rec_edge_hi_a) ? cmd->x1 : rec_edge_hi_a;
                y1 = (cmd->y1 < rec_span_hi_b) ? cmd->y1 : rec_span_hi_b;
                DL_CHECK_N(1);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = 0;
                    p->words.dl_arg_word = 0;
                }
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = G_FILLRECT | ((x1 & F5_G_FILLRECT_COORD_MASK) << 14) | ((y1 & F5_G_FILLRECT_COORD_MASK) << 2);
                    p->words.dl_arg_word = ((x0 & F5_G_FILLRECT_COORD_MASK) << 14) | ((y0 & F5_G_FILLRECT_COORD_MASK) << 2);
                }
            }
            if (cmd->flags & F5_RECT_FLAG_FILL_RECT) {
                break;
            }
        }
    }

    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_RDPPIPESYNC;
        p->words.dl_arg_word = 0;
    }
}

#define DL_REFILL(wm, cur) \
    { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        (cur)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *)_chunk); \
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds); \
    }
#define DL_CHECK_N_WM(n) \
    { \
        F5_PTR_CELL(Gfx) *_wm; \
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + (n) >= F5_PTR_LOAD((_wm = &dl_capacity_watermark), Gfx)) { \
            DL_REFILL(_wm, F5_PTR_GET(dl_write_cursor_ptr, Gfx)); \
        } \
    }
#define DL_EMIT_AND_CHECK(w0_expr, w1_expr, n) \
    { \
        Gfx *_cur = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx); \
        _cur->words.dl_cmd_word = (w0_expr); \
        _cur->words.dl_arg_word = (w1_expr); \
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + (n) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
            DL_REFILL(_wm, F5_PTR_GET(dl_write_cursor_ptr, Gfx)); \
        } \
    }
void frame_bucket_splicer(void) {
    Gfx *p;
    if (rect_supply_tbl_pp == 0) {
        return;
    }
    DL_CHECK_N_WM(0);
    DL_EMIT_AND_CHECK(G_RDPPIPESYNC, 0, 0);
    DL_EMIT_AND_CHECK(F5_G_OTHERMODE_RENDER, F5_G_RM_FILL_MODE, 0);
    DL_EMIT_AND_CHECK(F5_G_OTHERMODE_CYCLE, F5_G_CYCLE_FILL, 0);
    DL_EMIT_AND_CHECK(G_SETFILLCOLOR, F5_G_FILL_BLACK_PAIR, 1);
    {
        Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        _p->words.dl_cmd_word = 0;
        _p->words.dl_arg_word = 0;
    }
    DL_EMIT_AND_CHECK(G_FILLRECT | (((coldtbl_ptr.w - 1) & F5_G_FILLRECT_COORD_MASK) << 14) | ((rect_supply_tbl_pp & F5_G_FILLRECT_COORD_MASK) << 2), 0, 1);
    {
        Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        _p->words.dl_cmd_word = 0;
        _p->words.dl_arg_word = 0;
    }
    {
        Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        _p->words.dl_cmd_word = G_FILLRECT | (((coldtbl_ptr.w - 1) & F5_G_FILLRECT_COORD_MASK) << 14) | (((coldtbl_ptr.h - 1) & F5_G_FILLRECT_COORD_MASK) << 2);
        _p->words.dl_arg_word = ((coldtbl_ptr.h - rect_supply_tbl_pp) & F5_G_FILLRECT_COORD_MASK) << 2;
    }
}

void ring_cursor_zeroer(void) {
    rec_edge_lo_a = 0;
    coldtbl_ptr.owner_thread = F5_RUNNING_THREAD();
    rec_span_lo_b = 0;
    dl_cursor_snapshot = 0;
    rec_edge_hi_a = coldtbl_ptr.w - 1;
    rec_span_hi_b = coldtbl_ptr.h - 1;
    cblift_guarded_deref_host();
    ring_write_cursor = (u32)coldtbl_ptr.u78_view.dl_parity_ptr[coldtbl_ptr.dl_parity];
    child_link_cursor = (u32)g_dl_child_link_bufs[coldtbl_ptr.dl_parity];
    child_link_ring_count = 0;
    dl_segment_count = 0;
    stamp_index = 0;
    g_dl_renderer_table_cursor = 0;
    child_link_frame_count = 0;
    frame_seg_counter = 0;
    mem_zero_dcache(g_dl_seg_buckets, F5_SEG_BUCKETS_INIT_SIZE);
    g_dl_fb_patch_cmd_count = 0;
    g_dl_segment_stack_count = 0;
    g_dl_xform_rec_counter.w = 0;
    g_dl_saved_xform_parent = -1;
    te4_state_cell_p = -1;
    tier0_bucket_ptr.ptr = 0;
    coldtbl_age_pump();
}

void dl_frame_consume(void) {
    s32 lane;
    DisplayListChunk *chunk;
    u8 state_a;
    u8 state_b;
    u8 state_c;
    s32 seg_idx;
    s32 bucket_idx;

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        Gfx *cmds;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], Gfx);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], Gfx, (Gfx *)chunk);
        cmds = chunk->cmds;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, cmds);
    }

    {
        Gfx *snap = (Gfx *)dl_cursor_snapshot;
        if (snap != 0) {
            snap->words.dl_cmd_word = F5_G_DL_PUSH_LINK;
            snap->words.dl_arg_word = (u32)chunk;
        } else {
            Gfx *cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            dl_cursor_snapshot_w = (u32)cur;
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, cur + 1);
            cur->words.dl_cmd_word = F5_G_DL;
            cur->words.dl_arg_word = (u32)dl_frame_consume_ptr_value;
        }
    }

    mtx_slot_cache_b_w = INVALID_HANDLE_U32;
    mtx_slot_cache_a_w = INVALID_HANDLE_U32;
    seg_idx = 0;
    state_c = 0;
    if (dl_segment_count > 0) {
        do {
            s32 rec_idx;
            s32 inner_idx;
            u16 bound;

            rec_idx = dl_seg_record_table[seg_idx].rec_start;
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_DL;
                p->words.dl_arg_word = g_dl_seg_records[rec_idx].dl_start_addr - 8;
            }

            inner_idx = dl_seg_record_table[seg_idx].a_start;
            rec_idx++;
            if (inner_idx < dl_seg_record_table[seg_idx].a_end) {
                do {
                    DL_CHECK_N(0);
                    {
                        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        p->words.dl_cmd_word = F5_G_DL;
                        p->words.dl_arg_word = dl_renderer_table[inner_idx] - 8;
                    }
                    inner_idx++;
                } while ((s32)inner_idx < (s32)dl_seg_record_table[seg_idx].a_end);
            }

            state_b = 0;
            state_a = 0;
            if (rec_idx < dl_seg_record_table[seg_idx].rec_end) {
                do {
                    if (!(F5_PTR(SegDesc, g_dl_seg_records[rec_idx].desc)->render_flags & F5_RFLAG_ENV_COLOR_ALT)) {
                        dl_record_subwalk(rec_idx, &state_a, &state_b, &state_c);
                    }
                    bound = dl_seg_record_table[seg_idx].rec_end;
                    rec_idx++;
                } while ((s32)rec_idx < (s32)bound);
            }

            {
                rec_idx = 63;
                do {
                    StampNode *node = F5_PTR(StampNode, g_dl_seg_buckets[seg_idx].opaque[rec_idx]);
                    bucket_idx = rec_idx - 1;
                if (node != 0) {
                    do {
                    SegDesc *desc;
                    if (node->mtx_a != 0 && node->mtx_a != mtx_slot_cache_a_w) {
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_DMA_MTX_MAIN;
                            mtx_slot_cache_a_w = node->mtx_a;
                            p->words.dl_arg_word = mtx_slot_cache_a_w & F5_SEG_ADDR_MASK;
                        }
                    }
                    if (node->mtx_b != 0 && node->mtx_b != mtx_slot_cache_b_w) {
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_DMA_MTX_PROJ;
                            mtx_slot_cache_b_w = node->mtx_b;
                            p->words.dl_arg_word = mtx_slot_cache_b_w & F5_SEG_ADDR_MASK;
                        }
                    }
                    desc = F5_PTR(SegDesc, node->desc);
                    if (desc->render_flags & F5_RFLAG_XFORM_LIGHT_EN) {
                        if (state_a == 0) {
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_A;
                                p->words.dl_arg_word = (rsp_current_matrix_coeff_words[0] << 16) | (u16)rsp_current_matrix_coeff_words[1];
                            }
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_B;
                                p->words.dl_arg_word = rsp_current_matrix_coeff_words[2] << 16;
                            }
                            state_a = 1;
                        }
                        if (!(desc->render_flags & F5_RFLAG_XFORM_LIGHT_EN)) {
                            goto clear_a;
                        }
                    } else {
clear_a:
                        if (state_a != 0) {
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_A;
                                p->words.dl_arg_word = 0;
                            }
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_B;
                                p->words.dl_arg_word = 0;
                            }
                            state_a = 0;
                        }
                    }

                    if (desc->scissor_rect != 0) {
                        /* [pc_port] Bypass per-sector portal scissor in widescreen/high-FPS so
                         * sub-width portal rects never clip 16:9 edges or lag 120 FPS interpolation.
                         * Signal Naboo DMEM 0x120=1 so opaque sector draws force Z_CMP=1. */
                        int bypass = (pc_physics_fps_mode() >= 60 || pc_max_fps_cap() > pc_physics_fps_mode() || pc_widescreen_enabled());
                        u32 sr = bypass ? (u32)&g_dl_default_scissor_rect : desc->scissor_rect;
                        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), sr));
                        if (bypass) {
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_G_MW_SCISSOR_BYPASS;
                                p->words.dl_arg_word = 1;
                            }
                        }
                        state_b = 1;
                    } else if (state_b != 0) {
                        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u32)&g_dl_default_scissor_rect));
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_MW_SCISSOR_BYPASS;
                            p->words.dl_arg_word = 0;
                        }
                        state_b = 0;
                    }

                    DL_CHECK_N(1);
                    if (desc->render_flags & 1) {
                        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                        p[0].words.dl_cmd_word = F5_G_MW_MTX_SLOT_A;
                        p[0].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
                        p[1].words.dl_cmd_word = F5_G_MW_MTX_SLOT_B;
                        p[1].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
                    } else {
                        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                        p[0].words.dl_cmd_word = F5_G_MW_MTX_SLOT_A;
                        p[0].words.dl_arg_word = F5_RGBA_WHITE;
                        p[1].words.dl_cmd_word = F5_G_MW_MTX_SLOT_B;
                        p[1].words.dl_arg_word = F5_RGBA_WHITE;
                    }
                    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 2);
                    DL_CHECK_N(0);

                    if ((desc->render_flags & F5_RFLAG_ENV_COLOR_ALT) && coldtbl_ptr.alt_othermode_en != 0) {
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETENVCOLOR;
                            p->words.dl_arg_word = desc->color_a | F5_RGBA_RGB_MASK;
                        }
                    } else if (desc->render_flags & F5_RFLAG_ENV_ALPHA_ONLY) {
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETENVCOLOR;
                            p->words.dl_arg_word = (desc->alpha_byte << 24) | (desc->alpha_byte << 16) | (desc->alpha_byte << 8) | F5_RGBA_ALPHA_OPAQUE;
                        }
                    } else {
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETENVCOLOR;
                            p->words.dl_arg_word = F5_RGBA_WHITE;
                        }
                    }

                    if (!(desc->flags & F5_OBJ_FLAG_STATIC_DL)) {
                        if (!(desc->render_flags & 8)) {
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, seal_tail_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), desc));
                        } else {
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_G_DMA_LIGHT_HDR;
                                p->words.dl_arg_word = F5_G_LIGHT_HDR_DISABLE;
                            }
                        }
                    }

                    DL_CHECK_N(0);
                    {
                        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        p->words.dl_cmd_word = F5_G_DL;
                        p->words.dl_arg_word = node->dl_start_addr - 8;
                    }

                    node = F5_PTR(StampNode, node->next);
                    } while (node != 0);
                }
                    rec_idx = bucket_idx;
                } while (rec_idx >= 0);
            }

            rec_idx = dl_seg_record_table[seg_idx].rec_start + 1;
            if (rec_idx < dl_seg_record_table[seg_idx].rec_end) {
                do {
                    if (F5_PTR(SegDesc, g_dl_seg_records[rec_idx].desc)->render_flags & F5_RFLAG_ENV_COLOR_ALT) {
                        dl_record_subwalk(rec_idx, &state_a, &state_b, &state_c);
                    }
                    rec_idx++;
                } while ((s32)rec_idx < (s32)dl_seg_record_table[seg_idx].rec_end);
            }

            if (state_b != 0) {
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u32)&g_dl_default_scissor_rect));
                DL_CHECK_N(0);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = F5_G_MW_SCISSOR_BYPASS;
                    p->words.dl_arg_word = 0;
                }
            }
            if (state_c != 0) {
                DL_CHECK_N(0);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = F5_G_MW_SEG_STATE;
                    p->words.dl_arg_word = 0;
                }
            }

            inner_idx = dl_seg_record_table[seg_idx].b_start;
            if (inner_idx < dl_seg_record_table[seg_idx].b_end) {
                do {
                    DL_CHECK_N(0);
                    {
                        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        p->words.dl_cmd_word = F5_G_DL;
                        p->words.dl_arg_word = dl_renderer_table[inner_idx] - 8;
                    }
                    inner_idx++;
                } while ((s32)inner_idx < (s32)dl_seg_record_table[seg_idx].b_end);
            }

            {
                rec_idx = 31;
                do {
                    StampNode *node = F5_PTR(StampNode, g_dl_seg_buckets[seg_idx].xlu[rec_idx]);
                    bucket_idx = rec_idx - 1;
                if (node != 0) {
                    do {
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_DL;
                            p->words.dl_arg_word = node->dl_start_addr - 8;
                        }
                        node = F5_PTR(StampNode, node->next);
                    } while (node != 0);
                }
                    rec_idx = bucket_idx;
                } while (rec_idx >= 0);
            }

            seg_idx++;
        } while (seg_idx < dl_segment_count);
    }

    DL_CHECK_N(0);
    dl_cursor_snapshot = (u32)F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
}

void dl_record_subwalk(s32 rec_idx, u8 *state_a, u8 *state_b, u8 *state_c) {
    SegDesc *desc;

    if (g_dl_seg_records[rec_idx].mtx_a != 0 && mtx_slot_cache_a_w != g_dl_seg_records[rec_idx].mtx_a) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_DMA_MTX_MAIN;
            mtx_slot_cache_a_w = g_dl_seg_records[rec_idx].mtx_a;
            p->words.dl_arg_word = mtx_slot_cache_a_w & F5_SEG_ADDR_MASK;
        }
    }

    if (g_dl_seg_records[rec_idx].mtx_b != 0 && mtx_slot_cache_b_w != g_dl_seg_records[rec_idx].mtx_b) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_DMA_MTX_PROJ;
            mtx_slot_cache_b_w = g_dl_seg_records[rec_idx].mtx_b;
            p->words.dl_arg_word = mtx_slot_cache_b_w & F5_SEG_ADDR_MASK;
        }
    }

    desc = F5_PTR(SegDesc, g_dl_seg_records[rec_idx].desc);
    if ((desc->render_flags & F5_RFLAG_XFORM_LIGHT_EN) && *state_a == 0) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_A;
            p->words.dl_arg_word = (rsp_current_matrix_coeff_words[0] << 16) | (u16)rsp_current_matrix_coeff_words[1];
        }
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_B;
            p->words.dl_arg_word = rsp_current_matrix_coeff_words[2] << 16;
        }
        *state_a = 1;
    }
    if (!(desc->render_flags & F5_RFLAG_XFORM_LIGHT_EN) && *state_a != 0) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_A;
            p->words.dl_arg_word = 0;
        }
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SEG_CLIP_B;
            p->words.dl_arg_word = 0;
        }
        *state_a = 0;
    }

    if (desc->scissor_rect != 0) {
        int bypass = (pc_physics_fps_mode() >= 60 || pc_max_fps_cap() > pc_physics_fps_mode() || pc_widescreen_enabled());
        u32 sr = bypass ? (u32)&g_dl_default_scissor_rect : desc->scissor_rect;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), sr));
        if (bypass) {
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_MW_SCISSOR_BYPASS;
                p->words.dl_arg_word = 1;
            }
        }
        *state_b = 1;
    } else if (*state_b != 0) {
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u32)&g_dl_default_scissor_rect));
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SCISSOR_BYPASS;
            p->words.dl_arg_word = 0;
        }
        *state_b = 0;
    }

    DL_CHECK_N(1);
    if (desc->render_flags & 1) {
        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        p[0].words.dl_cmd_word = F5_G_MW_MTX_SLOT_A;
        p[0].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
        p[1].words.dl_cmd_word = F5_G_MW_MTX_SLOT_B;
        p[1].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
    } else {
        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        p[0].words.dl_cmd_word = F5_G_MW_MTX_SLOT_A;
        p[0].words.dl_arg_word = F5_RGBA_WHITE;
        p[1].words.dl_cmd_word = F5_G_MW_MTX_SLOT_B;
        p[1].words.dl_arg_word = F5_RGBA_WHITE;
    }
    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 2);
    DL_CHECK_N(0);

    if (desc->render_flags & F5_RFLAG_ENV_ALPHA_ONLY) {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_SETENVCOLOR;
        p->words.dl_arg_word = (desc->alpha_byte << 24) | (desc->alpha_byte << 16) | (desc->alpha_byte << 8) | desc->color_a;
    } else {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_SETENVCOLOR;
        p->words.dl_arg_word = F5_RGBA_ALPHA_OPAQUE;
    }

    if (desc->render_flags & F5_RFLAG_ENV_COLOR_ALT) {
        if (*state_c == 0) {
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_MW_SEG_STATE;
                p->words.dl_arg_word = 1;
            }
            *state_c = 1;
        }
        if (coldtbl_ptr.alt_othermode_en != 0) {
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = G_SETFOGCOLOR;
                p->words.dl_arg_word = (coldtbl_ptr.color_rgb[0] << 24) | (coldtbl_ptr.color_rgb[1] << 16) | (coldtbl_ptr.color_rgb[2] << 8) | desc->color_a;
            }
        }
    } else if (*state_c != 0) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SEG_STATE;
            p->words.dl_arg_word = 0;
        }
        *state_c = 0;
    }

    if (!(desc->flags & F5_OBJ_FLAG_STATIC_DL)) {
        if (!(desc->render_flags & 8)) {
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, seal_tail_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), desc));
        } else {
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_DMA_LIGHT_HDR;
                p->words.dl_arg_word = F5_G_LIGHT_HDR_DISABLE;
            }
        }
    }

    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_DL;
        p->words.dl_arg_word = g_dl_seg_records[rec_idx].dl_start_addr - 8;
    }
}

void dl_frame_seal(void) {
    F5_PTR_CELL(GfxDlFrameSeal) *wm;
    GfxDlFrameSeal *p;
    g_pc_frame_tick++;
    g_pc_cam_pass_idx = 0U;
    dl_frame_consume();
    F5_PTR_STORE(&dl_write_cursor_ptr, GfxDlFrameSeal, (GfxDlFrameSeal *)dl_cursor_snapshot);
    frame_bucket_splicer();
    F5_PTR_STORE(&dl_write_cursor_ptr, GfxDlFrameSeal,
        prof_draw(
            F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal),
            (u16)(rec_edge_hi_a / 10),
            (u16)((rec_span_hi_b - (rec_span_hi_b / 10)) - 7)
        ));
    F5_PTR_STORE(&dl_write_cursor_ptr, GfxDlFrameSeal,
        debug_font_dl_flush(F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal)));
    wm = (F5_PTR_CELL(GfxDlFrameSeal) *)&dl_capacity_watermark;
    if (F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal) >= F5_PTR_LOAD(wm, GfxDlFrameSeal)) {
        GfxDlFrameSeal *cur = F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal);
        s32 lane;
        DisplayListChunkDlFrameSeal *chunk;
        cur->dl_cmd_word = F5_G_CHUNK_LINK;
        cur->dl_arg_word = 0;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = (DisplayListChunkDlFrameSeal *)dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunkDlFrameSeal) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunkDlFrameSeal, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunkDlFrameSeal *tail = (DisplayListChunkDlFrameSeal *)F5_PTR_LOAD(F5_PTR_LOAD(&g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(GfxDlFrameSeal)), GfxDlFrameSeal);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, GfxDlFrameSeal, &chunk->cmds[31]);
        F5_PTR_STORE(F5_PTR_LOAD(&g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(GfxDlFrameSeal)), GfxDlFrameSeal, (GfxDlFrameSeal *)chunk);
        F5_PTR_STORE(&dl_write_cursor_ptr, GfxDlFrameSeal, chunk->cmds);
    }
    p = F5_PTR_FIELD_POSTINC(dl_write_cursor_ptr, GfxDlFrameSeal);
    p->dl_cmd_word = G_RDPFULLSYNC;
    p->dl_arg_word = 0;
    F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal)->dl_cmd_word = G_ENDDL;
    F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal)->dl_arg_word = 0;
}

void present_barrier_and_frame_record_drain(void)
{
    s32 i;
    if (coldtbl_ptr.rsp_done_msg_pending != 0)
    {
        osRecvMesg(&present_barrier_and_frame_record_drain_msgq, 0, 1);
        coldtbl_ptr.rsp_done_msg_pending = 0;
    }
    present_head_barrier();
    if (coldtbl_ptr.park_msg_pending != 0)
    {
        osRecvMesg(&present_barrier_msgq, 0, 1);
        coldtbl_ptr.park_msg_pending = 0;
    }
    frame_record_table_scan(INVALID_IDX_U8);
    do
    {
        dc0_lock_round();
        i = 0;
        vi_mutex_acquire();
        for (i = 0; i < vi_frame_record_table.count; i++)
        {
            unsigned short cur = vi_frame_record_table.states[i];
            if ((cur != 0) && (cur != 5))
            {
                break;
            }
        }

        sync_release_pair_post_b();
        if (i == vi_frame_record_table.count)
        {
            coldtbl_ptr.dc0_retry_flag = 0;
            break;
        }
    }
    while (1);
}

void frame_post_seal_gc(u8 mode) {
    u32 counters[4];
    u8 msg_b;
    if (coldtbl_ptr.rsp_done_msg_pending != 0) {
        osRecvMesg(((u8 *)(&present_barrier_and_frame_record_drain_msgq)), 0, 1);
    }
    present_head_barrier();
    dl_inflight_batch_freelist_drain();
    if (scene_seal_handle_p != 0) {
        F5_CALL_VOID_FN(scene_seal_handle_p);
    }
    msg_b = coldtbl_ptr.park_msg_pending;
    if (g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity] != 0) {
        if (msg_b != 0) {
            osRecvMesg(((u8 *)(&present_barrier_msgq)), 0, 1);
        }
        osDpGetCounters(counters);
        prof_add_time(3, (u32)((f32)counters[1] * 0.77034f));
        prof_add_time(4, (u32)((f32)counters[2] * 0.77034f));
        prof_add_time(5, (u32)((f32)counters[3] * 0.77034f));
        osDpSetStatus(F5_DPC_CLR_CTRS);
        if (g_profiler_rdp_enabled != 0) {
            counters[0] = read_and_clear_rsp_dmem_word_5bc() & F5_SEG_ADDR_MASK;
            prof_add_time(0, (u32)((f32)counters[0] * 0.77034f));
        }
        frame_record_table_scan(mode);
        coldtbl_ptr.sealed_frame_pending = 1;
    } else {
        coldtbl_ptr.park_msg_pending = coldtbl_ptr.rsp_done_msg_pending = 0;
        frame_record_table_scan(mode);
    }
    while (g_vi_reset_halt_flag != 0) {
    }
    coldtbl_ptr.dl_parity ^= 1;
    dl_vertex_slot_hash_hash_entries[g_dl_vtx_hash_gc_cursor++].gen = 0;
    if (g_dl_vtx_hash_gc_cursor >= 0x20) {
        g_dl_vtx_hash_gc_cursor = 0;
    }
}

static s32 g_pc_seg_split_active = 0;
static u32 g_pc_seg_cam_slot = 0;
static f32 g_pc_world_stack[32][12];
static s32 g_pc_world_depth = 0;

static inline u32 pc_mix_naboo_mtx_id(u32 seg, u32 key) {
    u32 h = key ^ ((seg + 1U) * 0x9E3779B1U);
    h ^= h >> 16;
    h *= 0x85EBCA6BU;
    h ^= h >> 13;
    h *= 0xC2B2AE35U;
    h ^= h >> 16;
    if (h == 0U || h >= 0xFFFFFFFEU) {
        h = 1U;
    }
    return h;
}

static void pc_mtx4x3_to_model16(const f32 *w, f32 out[16]) {
    s32 row;
    for (row = 0; row < 3; row++) {
        out[row * 4 + 0] = w[0 * 3 + row];
        out[row * 4 + 1] = w[1 * 3 + row];
        out[row * 4 + 2] = w[2 * 3 + row];
        out[row * 4 + 3] = 0.0f;
    }
    out[12] = 256.0f * w[9];
    out[13] = 256.0f * w[10];
    out[14] = 256.0f * w[11];
    out[15] = 1.0f;
}

static s32 pc_is_identity_3x3(const f32 *m) {
    s32 r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            f32 d = m[r * 3 + c] - ((r == c) ? 1.0f : 0.0f);
            if (d < 0.0f) d = -d;
            if (d > 1e-4f) return 0;
        }
    }
    return 1;
}

static void pc_build_cam_view_proj(const f32 *v, const f32 p[4][4], f32 outV[16], f32 outP[16]) {
    s32 i;
    for (i = 0; i < 3; i++) {
        outV[i * 4 + 0] =  v[0 * 3 + i];
        outV[i * 4 + 1] = -v[1 * 3 + i];
        outV[i * 4 + 2] = -v[2 * 3 + i];
        outV[i * 4 + 3] =  0.0f;
    }
    outV[12] =  256.0f * v[9];
    outV[13] = -256.0f * v[10];
    outV[14] = -256.0f * v[11];
    outV[15] =  1.0f;

    for (i = 0; i < 16; i++) {
        outP[i] = 0.0f;
    }
    outP[0]  =  p[0][0];
    outP[5]  =  p[1][1];
    outP[10] = -p[2][2];
    outP[11] = -1.0f;
    outP[14] =  256.0f * p[2][3];
}

extern u8 g_water_draw_node[];
extern s32 g_terrain_cam_grid_x;
extern s32 g_terrain_cam_grid_z;
extern F5_PTR_CELL(void) g_hud_craft_radar_obj;
extern float pc_widescreen_rt64_aspect_scale(void);

/* [pc_port] Per-meshpart world-position discontinuity tracker for 120+ FPS
 * RT64 transform interpolation. Looping actors (e.g. demo spline fighters
 * wrapping from the end of a spline back to s=0) reuse the same part_pp
 * address across a single-frame teleport. Bumping a generation counter mixed
 * into the RT64 transform ID on any large position jump (>20 world units) or
 * multi-frame visibility gap prevents RT64 from interpolating objects
 * backwards across the screen. */
typedef struct {
    u32 key;
    u32 frame_seq;
    u32 gen;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    u8 has_vel;
} PcXformHistEntry;

#define PC_XFORM_HIST_SIZE 1024U
#define PC_XFORM_HIST_MASK (PC_XFORM_HIST_SIZE - 1U)

static PcXformHistEntry g_pc_xform_hist[PC_XFORM_HIST_SIZE];

static u32 pc_xform_discontinuity_gen(u32 hist_key, f32 wx, f32 wy, f32 wz) {
    u32 fseq = g_pc_frame_tick;
    u32 idx = (hist_key ^ (hist_key >> 11) ^ (hist_key >> 22)) & PC_XFORM_HIST_MASK;
    u32 probe;
    PcXformHistEntry *slot = NULL;
    for (probe = 0; probe < 8U; probe++) {
        PcXformHistEntry *e = &g_pc_xform_hist[(idx + probe) & PC_XFORM_HIST_MASK];
        if (e->key == hist_key) {
            slot = e;
            break;
        }
        if (e->key == 0U || (fseq - e->frame_seq) > 8U) {
            if (slot == NULL) {
                slot = e;
            }
        }
    }
    if (slot == NULL) {
        slot = &g_pc_xform_hist[idx];
    }
    if (slot->key == hist_key) {
        if (slot->frame_seq != fseq) {
            f32 dx = wx - slot->x;
            f32 dy = wy - slot->y;
            f32 dz = wz - slot->z;
            f32 dist_sq = dx * dx + dy * dy + dz * dz;
            s32 jumped = 0;
            if ((fseq - slot->frame_seq) > 2U) {
                jumped = 1;
            } else if (slot->has_vel) {
                f32 dvx = dx - slot->vx;
                f32 dvy = dy - slot->vy;
                f32 dvz = dz - slot->vz;
                f32 dv_sq = dvx * dvx + dvy * dvy + dvz * dvz;
                f32 prev_sq = slot->vx * slot->vx + slot->vy * slot->vy + slot->vz * slot->vz;
                /* Teleport / spline wrap: sudden velocity change much larger than
                 * prior speed (e.g. reversing 105 units in 1 frame after moving 1.8/frame). */
                if (dist_sq > (20.0f * 20.0f) && dv_sq > (prev_sq * 16.0f + 400.0f)) {
                    jumped = 1;
                }
            } else if (dist_sq > (40.0f * 40.0f)) {
                jumped = 1;
            }
            if (jumped) {
                slot->gen++;
                slot->has_vel = 0;
            } else {
                slot->vx = dx;
                slot->vy = dy;
                slot->vz = dz;
                slot->has_vel = 1;
            }
            slot->x = wx;
            slot->y = wy;
            slot->z = wz;
            slot->frame_seq = fseq;
        }
    } else {
        slot->key = hist_key;
        slot->frame_seq = fseq;
        slot->gen = 0U;
        slot->x = wx;
        slot->y = wy;
        slot->z = wz;
        slot->vx = 0.0f;
        slot->vy = 0.0f;
        slot->vz = 0.0f;
        slot->has_vel = 0;
    }
    return slot->gen;
}

/* [pc_port] Per-segment camera-cut detector so 120+ FPS RT64 camera
 * interpolation never lerps across a hard cutscene camera cut. */
typedef struct {
    u32 frame_seq;
    u32 gen;
    f32 cx, cy, cz;
    f32 fx, fy, fz;
    u8 valid;
} PcCamHistEntry;

static PcCamHistEntry g_pc_cam_hist[8];

static u32 pc_cam_cut_gen(u32 seg_idx, const f32 *v) {
    u32 slot_idx = seg_idx & 7U;
    PcCamHistEntry *e = &g_pc_cam_hist[slot_idx];
    u32 fseq = g_pc_frame_tick;
    /* v is inv(pose_to_mtx34_scaled(cam, S)), so its 3x3 rows have length 1/S
     * and v[9..11] = -(R^T / S) * cam_pos. Normalize by row norm^2 to recover
     * unscaled world camera position and unit forward direction. */
    f32 s2 = v[6] * v[6] + v[7] * v[7] + v[8] * v[8];
    f32 inv_s2 = (s2 > 1e-12f) ? (1.0f / s2) : 1.0f;
    f32 inv_s = (s2 > 1e-12f) ? (1.0f / sqrtf(s2)) : 1.0f;
    f32 cx = -(v[0] * v[9] + v[3] * v[10] + v[6] * v[11]) * inv_s2;
    f32 cy = -(v[1] * v[9] + v[4] * v[10] + v[7] * v[11]) * inv_s2;
    f32 cz = -(v[2] * v[9] + v[5] * v[10] + v[8] * v[11]) * inv_s2;
    f32 fx = v[6] * inv_s;
    f32 fy = v[7] * inv_s;
    f32 fz = v[8] * inv_s;
    if (e->valid) {
        if (e->frame_seq != fseq) {
            f32 dx = cx - e->cx;
            f32 dy = cy - e->cy;
            f32 dz = cz - e->cz;
            f32 dist_sq = dx * dx + dy * dy + dz * dz;
            f32 fdot = fx * e->fx + fy * e->fy + fz * e->fz;
            if (dist_sq > (40.0f * 40.0f) || fdot < 0.5f || (fseq - e->frame_seq) > 2U) {
                e->gen++;
            }
            e->cx = cx; e->cy = cy; e->cz = cz;
            e->fx = fx; e->fy = fy; e->fz = fz;
            e->frame_seq = fseq;
        }
    } else {
        e->valid = 1;
        e->frame_seq = fseq;
        e->gen = 0U;
        e->cx = cx; e->cy = cy; e->cz = cz;
        e->fx = fx; e->fy = fy; e->fz = fz;
    }
    return e->gen;
}

void scene_node_meshpart_xform_walk(XformSceneNode *node, void *parent_mtx, void *parent_rsp, XformCtx *ctx) {
    u8 local_rsp[F5_MTX_BYTES];
    u8 local_mtx[F5_MTX_BYTES];
    f32 local_world[12];
    f32 model16[16];
    do {
        F5_PTR_CELL(MeshPart) *part_pp = (F5_PTR_CELL(MeshPart) *)(u32)node->part_head;
        u32 pc_part_mtx_key = (u32)(unsigned long long)part_pp;
        matrix_invert_scale_rsp_pack(part_pp, parent_mtx, parent_rsp, local_mtx, local_rsp);
        if (g_pc_seg_split_active) {
            const f32 *part_m = (const f32 *)((const u8 *)part_pp + 4);
            u32 mtx_key = pc_part_mtx_key;
            if ((void *)node == (void *)g_water_draw_node) {
                /* Terrain/water draw node snaps its model matrix to integer grid cell
                 * (g_terrain_cam_grid_x, g_terrain_cam_grid_z) while shifting strip vertices
                 * by the exact opposite offset. Mix the grid cell into the RT64 transform ID
                 * so high-FPS interpolation never lerps across a tile-origin snap while
                 * keeping camera view/proj interpolation smooth at 120+ FPS. */
                mtx_key ^= ((u32)g_terrain_cam_grid_x * 0x45D9F3BU) ^ ((u32)g_terrain_cam_grid_z * 0x27D4EB2DU);
            }
            math_scalar_util_3(g_pc_world_stack[g_pc_world_depth], part_m, local_world);
            {
                /* [widescreen] Anchor the 3D radar disc (CraftRadarObj XformSceneNode at +0x884)
                 * to the right viewport edge by the exact same pixel shift as G_EX_ORIGIN_RIGHT:
                 * +((aspect_scale - 1.0) * z / proj[0][0]) in view X keeps the 3D minimap disc
                 * dead-center inside its 2D right-anchored bezel at any aspect ratio and FOV. */
                u8 *radar_obj = F5_PTR_GET(g_hud_craft_radar_obj, u8);
                if (radar_obj != (u8 *)0 && (void *)node == (void *)(radar_obj + 0x884)) {
                    f32 aspect_scale = pc_widescreen_rt64_aspect_scale();
                    f32 m0 = matrix_scale_diagonal_block.matrix[0][0];
                    if (aspect_scale > 1.001f && m0 > 0.01f) {
                        local_world[9] += (aspect_scale - 1.0f) * local_world[11] / m0;
                    }
                }
            }
            {
                u32 hist_key = (((u32)dl_segment_count + 1U) << 28) ^ mtx_key;
                u32 gen = pc_xform_discontinuity_gen(hist_key, local_world[9], local_world[10], local_world[11]);
                mtx_key ^= gen * 0x9E3779B9U;
            }
            pc_part_mtx_key = mtx_key;
            pc_mtx4x3_to_model16(local_world, model16);
            pc_gfx_tag_matrix_split((u32)ring_write_cursor & F5_SEG_ADDR_MASK,
                                    pc_mix_naboo_mtx_id((u32)dl_segment_count, mtx_key),
                                    g_pc_seg_cam_slot, model16, 0);
        }
        if (F5_PTR_LOAD(part_pp, MeshPart) != 0) {
            s32 first = 1;
            if (F5_PTR_LOAD(part_pp, MeshPart)->render_flags & F5_RFLAG_XFORM_LIGHT_EN) {
                matrix_invert_scale_rsp_pack(part_pp, ctx->inv_scale_mtx, (void *)0, scene_node_meshpart_xform_ptr_value, (void *)0);
                if (g_pc_seg_split_active) {
                    const f32 *part_m = (const f32 *)((const u8 *)part_pp + 4);
                    if (pc_is_identity_3x3(part_m)) {
                        pc_mtx4x3_to_model16(part_m, model16);
                        pc_gfx_tag_matrix_split((u32)ring_write_cursor & F5_SEG_ADDR_MASK,
                                                pc_mix_naboo_mtx_id((u32)dl_segment_count, pc_part_mtx_key),
                                                g_pc_seg_cam_slot, model16, 1);
                    }
                }
            }
            F5_PTR_SET(te4_cursor, MeshPart, F5_PTR_LOAD(part_pp, MeshPart));
            while (F5_PTR_GET(te4_cursor, MeshPart) != 0) {
                if (!(F5_PTR_GET(te4_cursor, MeshPart)->render_flags & 8) && !(F5_PTR_GET(te4_cursor, MeshPart)->flags & F5_OBJ_FLAG_STATIC_DL) && (F5_PTR_GET(te4_cursor, MeshPart)->draw_enable != 0 || ctx->force_draw != 0)) {
                    u32 flags_c;
                    F5_BE_U32_HI16_AND_EQ(F5_PTR_GET(te4_cursor, MeshPart)->packed_xform, F5_XFORM_FLAGS_HI_MASK);
                    if (first != 0) {
                        s32 cnt;
                        c_memcpy(F5_PTR_GET(xform_rec_array_base_pp, u8) + g_dl_xform_rec_counter.w * F5_XFORM_REC_STRIDE, local_rsp, F5_XFORM_REC_STRIDE);
                        cnt = g_dl_xform_rec_counter.w;
                        first = 0;
                        F5_BE_U32_HI16_OR_EQ(F5_PTR_GET(te4_cursor, MeshPart)->packed_xform, cnt);
                        g_dl_xform_rec_counter.w = cnt + 1;
                    } else {
                        F5_BE_U32_HI16_OR_EQ(F5_PTR_GET(te4_cursor, MeshPart)->packed_xform, g_dl_xform_rec_counter.w - 1);
                    }
                    flags_c = F5_PTR_GET(te4_cursor, MeshPart)->render_flags;
                    F5_PTR_GET(te4_cursor, MeshPart)->xform_parent = (flags_c & 2) ? (u16)g_dl_saved_xform_parent :
                                               ((flags_c & F5_OBJ_FLAG_COMPACT_VTX) ? (u16)te4_state_cell_p : -1);
                }
                thng_build_dispatch(local_mtx, F5_PTR_GET(te4_cursor, MeshPart));
                F5_PTR_SET(te4_cursor, MeshPart, F5_PTR(struct MeshPart, F5_PTR_GET(te4_cursor, MeshPart)->next));
            }
        } else {
            c_memcpy(F5_PTR_GET(xform_rec_array_base_pp, u8) + g_dl_xform_rec_counter.w * F5_XFORM_REC_STRIDE, local_rsp, F5_XFORM_REC_STRIDE);
            g_dl_xform_rec_counter.w++;
        }
        g_dl_cur_rsp_mtx_ptr = (u32)F5_PTR_FIELD_POSTINC(ring_write_cursor, Mtx64);
        te4_state_cell_p = g_dl_xform_rec_counter.h.lo - 1;
        if (node->child != 0) {
            Mtx64 *saved_parent_mtx = (Mtx64 *)g_dl_parent_rsp_mtx_ptr;
            Mtx64 *saved_cur_mtx = (Mtx64 *)g_dl_cur_rsp_mtx_ptr;
            u16 saved_state = (u16)te4_state_cell_p;
            u16 saved_parent_idx = (u16)g_dl_saved_xform_parent;
            g_dl_parent_rsp_mtx_ptr = ring_write_cursor - F5_MTX_BYTES;
            g_dl_saved_xform_parent = te4_state_cell_p;
            g_dl_cur_rsp_mtx_ptr = 0;
            te4_state_cell_p = -1;
            {
                s32 saved_split_active = g_pc_seg_split_active;
                if (g_pc_seg_split_active) {
                    if (g_pc_world_depth + 1 < 32) {
                        s32 wi;
                        g_pc_world_depth++;
                        for (wi = 0; wi < 12; wi++) {
                            g_pc_world_stack[g_pc_world_depth][wi] = local_world[wi];
                        }
                    } else {
                        g_pc_seg_split_active = 0;
                    }
                }
                scene_node_meshpart_xform_walk(F5_PTR(XformSceneNode, node->child), local_mtx, local_rsp, ctx);
                if (saved_split_active && g_pc_seg_split_active) {
                    g_pc_world_depth--;
                }
                g_pc_seg_split_active = saved_split_active;
            }
            g_dl_parent_rsp_mtx_ptr = (u32)saved_parent_mtx;
            g_dl_cur_rsp_mtx_ptr = (u32)saved_cur_mtx;
            te4_state_cell_p = saved_state;
            g_dl_saved_xform_parent = saved_parent_idx;
        }
        node = F5_PTR(XformSceneNode, node->sibling);
    } while (node != 0);
}

void matrix_invert_scale_rsp_pack(XformPart *part, Mtx4x3 *parent_mtx, void *parent_rsp, Mtx4x3 *local_mtx, void *local_rsp) {
    u8 tmp[F5_MTX_BYTES];
    Mtx4x4 scaled;
    void *m = part->matrix;
    s32 i;
    if (local_rsp != 0) {
        if (parent_rsp != 0) {
            mtx_inverse_3x3(tmp, m);
            math_scalar_util_3(tmp, parent_rsp, local_rsp);
        } else {
            mtx_inverse_3x3(local_rsp, m);
        }
    }
    math_scalar_util_3(parent_mtx, m, local_mtx);
    for (i = 0; i < 3; i++) {
        scaled.matrix[0][i] = local_mtx->matrix[0][i] * matrix_scale_diagonal_block.matrix[0][0];
        scaled.matrix[1][i] = local_mtx->matrix[1][i] * matrix_scale_diagonal_block.matrix[1][1];
        scaled.matrix[2][i] = local_mtx->matrix[2][i] * matrix_scale_diagonal_block.matrix[2][2];
        scaled.matrix[3][i] = local_mtx->matrix[2][i];
    }
    scaled.matrix[0][3] = local_mtx->matrix[3][0] * matrix_scale_diagonal_block.matrix[0][0];
    scaled.matrix[1][3] = local_mtx->matrix[3][1] * matrix_scale_diagonal_block.matrix[1][1];
    scaled.matrix[2][3] = local_mtx->matrix[3][2] * matrix_scale_diagonal_block.matrix[2][2] + matrix_scale_diagonal_block.matrix[2][3];
    scaled.matrix[3][3] = local_mtx->matrix[3][2];
    rsp_matrix_pack( (Mtx4x4 *)ring_write_cursor, &scaled);
}

Gfx *dl_scissor_state_cmd_emit(Gfx *cur, f32 *rect) {
    F5_PTR_CELL(Gfx) *wm;
    s32 x0 = (s32)(g_dl_viewport_width_f * (rect[0] + 1.0f) * 0.5f - 1.0f);
    s32 x1 = (s32)(g_dl_viewport_width_f * (rect[1] + 1.0f) * 0.5f + 1.0f);
    s32 y0 = (s32)(lvlscene_divisor_f * (rect[2] + 1.0f) * 0.5f - 1.0f);
    s32 y1 = (s32)(lvlscene_divisor_f * (rect[3] + 1.0f) * 0.5f + 1.0f);
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= (s16)g_dl_viewport_width) {
        x1 = ((s32)g_dl_viewport_width <= 1023) ? (s32)g_dl_viewport_width : 1023;
    }
    if (y1 >= (s16)g_dl_viewport_height) {
        y1 = ((s32)g_dl_viewport_height <= 1023) ? (s32)g_dl_viewport_height : 1023;
    }
    wm = &dl_capacity_watermark;
    if (cur >= F5_PTR_LOAD(wm, Gfx)) {
        s32 lane;
        DisplayListChunk *chunk;
        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
        cur->words.dl_arg_word = 0;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
        cur = chunk->cmds;
    }
    if (coldtbl_ptr.dup_fb_flag != 0) {
        dl_segment_addr_stack[g_dl_segment_stack_count++] = (u32)cur;
    }
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = G_SETSCISSOR | (((s32)((f32)x0 * 4.0f) & F5_G_COORD_12BIT_MASK) << 12) | ((s32)((f32)y0 * 4.0f) & F5_G_COORD_12BIT_MASK);
        _p->words.dl_arg_word = (((s32)((f32)x1 * 4.0f) & F5_G_COORD_12BIT_MASK) << 12) | ((s32)((f32)y1 * 4.0f) & F5_G_COORD_12BIT_MASK);
    }
    return cur;
}

#define DL_EMIT_GLOBAL(w0_val, w1_val) { \
    Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx); \
    _p->words.dl_cmd_word = (w0_val); \
    _p->words.dl_arg_word = (w1_val); \
}
#define DL_CHECK_CUR0() { \
    if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *)_chunk); \
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds); \
    } \
}
void dl_segment_begin(CanvasCtx *pCamArg) {
    f32 mtx[4][4];
    f32 near_p;
    f32 far_p;
    f32 sum;
    u32 norm;
    u16 w;
    u16 h;
    u16 cx;
    u16 cy;
    s32 half_w;
    s32 half_h;
    f32 fw;
    f32 fh;
    f32 z0;
    f32 z1;
    f32 c0;
    f32 c1;
    f32 fog_near_ndc;
    f32 diff;
    f32 fog_far_ndc;

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        DisplayListChunk *chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], Gfx);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], Gfx, (Gfx *)chunk);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, chunk->cmds);
    }

    {
        u16 (*tbl)[6] = (u16 (*)[6])dl_seg_record_table;
        u16 *rec = tbl[dl_segment_count];
        u16 seg_idx = frame_seg_counter;
        rec[0] = seg_idx;
        g_dl_seg_records[(s16)seg_idx].dl_start_addr = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        g_dl_seg_records[(s16)seg_idx].mtx_a = 0;
        g_dl_seg_records[(s16)seg_idx].mtx_b = 0;
        frame_seg_counter = seg_idx + 1;
        g_dl_seg_records[(s16)seg_idx].desc = (u32)0;
    }

    DL_EMIT_GLOBAL(G_RDPPIPESYNC, 0);
    DL_EMIT_GLOBAL(F5_G_MW_SEG_CLIP_A, 0);
    DL_EMIT_GLOBAL(F5_G_MW_SEG_CLIP_B, 0);
    DL_EMIT_GLOBAL(F5_G_DMA_RSP_PARAMS, (u32)&g_dl_rsp_param_vec3_s16 & F5_SEG_ADDR_MASK);

    near_p = pCamArg->near_z;
    far_p = pCamArg->far_z;
    /* [pc_port widescreen] Pull the perspective near clip plane closer in
     * widescreen. On N64, near_z is pushed far out (0.04..0.375) to preserve
     * 16-bit Z-buffer precision while close walls beside the camera sit outside
     * the 4:3 FOV. In 16:9 widescreen those walls enter the extended horizontal
     * wings and get sliced open by the near plane. RT64 uses a 32-bit float
     * depth buffer, so scaling near_p by 0.1x removes edge near-clip holes
     * while fog distances remain consistent (recomputed below from near_p). */
    if (pc_widescreen_enabled() && far_p > near_p && near_p > 0.003f) {
        near_p *= 0.1f;
        if (near_p < 0.003f) {
            near_p = 0.003f;
        }
    }
    sum = near_p + far_p;
    g_dl_cam_near_z = near_p;
    g_dl_cam_far_z = far_p;
    if (sum > 2.0f) {
        norm = (u16)(u32)(131072.0f / sum);
        if (norm == 0) {
            norm = 1;
        }
    } else {
        norm = INVALID_IDX_U16;
    }
    DL_EMIT_GLOBAL(F5_G_MW_DEPTH_NORM, norm);

    w = pCamArg->width;
    h = pCamArg->height;
    {
        s32 sw = (s16)w;
        s32 sh = (s16)h;
        fw = (f32)sw;
        fh = (f32)sh;
        cx = pCamArg->half_width;
        half_w = sw >> 1;
        rec_edge_lo_a = cx - half_w;
        cy = pCamArg->half_height;
        half_h = sh >> 1;
    }
    rec_span_lo_b = cy - half_h;
    rec_edge_hi_a = cx + half_w - 1;
    rec_span_hi_b = cy + half_h - 1;
    g_dl_viewport_width = w;
    g_dl_viewport_width_f = fw;
    g_dl_viewport_height = h;
    lvlscene_divisor_f = fh;
    g_dl_segment_light_list = (u32)pCamArg->light_list;
    perspective_matrix_build(
        matrix_scale_diagonal_block.matrix,
        pCamArg->fov,
        (fw / fh) * ((f32)coldtbl_ptr.full_h / (f32)coldtbl_ptr.w) * coldtbl_ptr.aspect,
        near_p,
        far_p
    );

    {
        g_dl_persp_z_coef = matrix_scale_diagonal_block.matrix[2][2];
        g_dl_persp_z_bias = matrix_scale_diagonal_block.matrix[2][3] * 256.0f;
        g_dl_viewport.vp.vtrans[0] = g_dl_viewport.vp.vscale[0] = g_dl_viewport_width * 2;
        g_dl_viewport.vp.vtrans[1] = g_dl_viewport.vp.vscale[1] = g_dl_viewport_height * 2;
        DL_EMIT_GLOBAL(F5_G_DMA_VIEWPORT, (u32)&g_dl_viewport & F5_SEG_ADDR_MASK);
    }

    if (coldtbl_ptr.grad_start < g_dl_cam_near_z) {
        z0 = g_dl_cam_near_z * 256.0f;
    } else {
        z0 = coldtbl_ptr.grad_start * 256.0f;
    }
    z0 = (g_dl_persp_z_coef * z0 + g_dl_persp_z_bias) / z0;
    if (z0 < -1.0f) {
        c0 = -1.0f;
    } else if (z0 > 1.0f) {
        c0 = 1.0f;
    } else {
        c0 = z0;
    }
    fog_near_ndc = (c0 + 1.0f) * 0.5f;

    if (coldtbl_ptr.grad_end < g_dl_cam_near_z) {
        z1 = g_dl_cam_near_z * 256.0f;
    } else {
        z1 = coldtbl_ptr.grad_end * 256.0f;
    }
    z1 = (g_dl_persp_z_coef * z1 + g_dl_persp_z_bias) / z1;
    if (z1 < -1.0f) {
        c1 = -1.0f;
    } else if (z1 > 1.0f) {
        c1 = 1.0f;
    } else {
        c1 = z1;
    }
    fog_far_ndc = (c1 + 1.0f) * 0.5f;

    if ((fog_far_ndc <= fog_near_ndc) || (fog_far_ndc - fog_near_ndc < 0.0001f)) {
        fog_near_ndc = fog_far_ndc - 0.0001f;
    }
    diff = fog_far_ndc - fog_near_ndc;

    {
        f32 inv1 = 0.5f / diff;
        f32 inv2 = (0.5f - fog_near_ndc) / diff;
        Gfx *cmdScaleX = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        Gfx *cmdScaleY;
        cmdScaleX->words.dl_cmd_word = F5_G_MW_FOG_SCALE;
        cmdScaleX->words.dl_arg_word = (s32)(inv1 * 65536.0f);
        cmdScaleY = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        cmdScaleY->words.dl_cmd_word = F5_G_MW_FOG_OFFSET;
        cmdScaleY->words.dl_arg_word = (s32)(inv2 * 65536.0f);
    }
    DL_EMIT_GLOBAL(G_SETFOGCOLOR, ((u32)coldtbl_ptr.color_rgb[0] << 24) | ((u32)coldtbl_ptr.color_rgb[1] << 16) | ((u32)coldtbl_ptr.color_rgb[2] << 8) | F5_RGBA_ALPHA_OPAQUE_U);

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (f32 *)(&g_dl_default_scissor_rect)));

    {
        u8 is_first_seg_of_frame = (dl_segment_count == 0 && g_dl_fb_patch_cmd_count == 0);
        u8 eff_pass1 = (coldtbl_ptr.pass_cmd_en != 0) ? coldtbl_ptr.do_pass1 : 0;
        u8 eff_pass0 = (coldtbl_ptr.pass_cmd_en != 0) ? coldtbl_ptr.do_pass0 : 0;
        u8 forced_black_clear = 0;
        /* [pc_port widescreen] On the first segment of a frame (g_dl_fb_patch_cmd_count == 0),
         * if no color clear is scheduled, force a pure-black clear so 16:9 widescreen
         * left/right wings never retain stale page-flip tiles or menu text trails. */
        if (is_first_seg_of_frame &&
            pc_widescreen_enabled() && ushort_tbl_p == 0 && eff_pass1 == 0) {
            eff_pass1 = 1;
            forced_black_clear = 1;
        }
        if (eff_pass1 != 0 || eff_pass0 != 0) {
            if (forced_black_clear) {
                u8 saved_r = coldtbl_ptr.fill_r;
                u8 saved_g = coldtbl_ptr.fill_g;
                u8 saved_b = coldtbl_ptr.fill_b;
                coldtbl_ptr.fill_r = 0;
                coldtbl_ptr.fill_g = 0;
                coldtbl_ptr.fill_b = 0;
                dl_cmd_append(eff_pass1, eff_pass0);
                coldtbl_ptr.fill_r = saved_r;
                coldtbl_ptr.fill_g = saved_g;
                coldtbl_ptr.fill_b = saved_b;
            } else {
                dl_cmd_append(eff_pass1, eff_pass0);
            }
        }

        DL_CHECK_CUR0();
        DL_EMIT_GLOBAL(G_SETZIMG, coldtbl_ptr.seg_base + KSEG0_U);

        /* [pc_port] Clear the depth buffer to far (0xFFFC) ONCE on the very first
         * segment of a frame (never on subsequent passes after frame_counter_reset(),
         * which resets dl_segment_count to 0 between pass_space_bg terrain and
         * pass_main actors — clearing there would wipe terrain depth so actors draw
         * on top of hills!). */
        if (is_first_seg_of_frame && coldtbl_ptr.seg_base != 0 && coldtbl_ptr.w > 0 && coldtbl_ptr.h > 0 &&
            (pc_physics_fps_mode() >= 60 || pc_max_fps_cap() > pc_physics_fps_mode() || pc_widescreen_enabled())) {
            u32 z_addr = coldtbl_ptr.seg_base;
            u32 cw = (u32)coldtbl_ptr.w;
            u32 ch = (u32)coldtbl_ptr.h;
            u32 lrx = ((cw - 1U) & F5_G_COORD_10BIT_MASK) << 2;
            u32 lry = ((ch - 1U) & F5_G_COORD_10BIT_MASK) << 2;
            DL_CHECK_CUR0();
            DL_EMIT_GLOBAL(((cw - 1U) & F5_G_COORD_12BIT_MASK) | F5_G_SETCIMG_ZBUF_16B, z_addr);
            DL_CHECK_CUR0();
            DL_EMIT_GLOBAL(F5_G_OTHERMODE_CYCLE, F5_G_CYCLE_FILL);
            DL_CHECK_CUR0();
            DL_EMIT_GLOBAL(G_SETFILLCOLOR, F5_G_FILL_ZBUF_CLEAR);
            DL_CHECK_CUR0();
            DL_EMIT_GLOBAL(G_FILLRECT | (lrx << 12) | lry, 0U);
            DL_CHECK_CUR0();
            DL_EMIT_GLOBAL(G_RDPPIPESYNC, 0U);
            DL_CHECK_CUR0();
            DL_EMIT_GLOBAL(F5_G_OTHERMODE_CYCLE, 0U);
        }
    }

    DL_CHECK_CUR0();
    g_dl_fb_patch_cmd_ptrs[g_dl_fb_patch_cmd_count++] = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    DL_EMIT_GLOBAL(((coldtbl_ptr.w - 1) & F5_G_COORD_12BIT_MASK) | F5_G_SETCIMG_RGBA16, 0);

    DL_CHECK_CUR0();
    if (coldtbl_ptr.dup_fb_flag != 0) {
        dl_segment_addr_stack[g_dl_segment_stack_count++] = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    }

    {
        s32 sc_x1 = rec_edge_hi_a;
        s32 sc_y1 = rec_span_hi_b;
        if (sc_x1 == (s32)g_dl_viewport_width - 1 && (s32)g_dl_viewport_width <= 1023) {
            sc_x1 = (s32)g_dl_viewport_width;
        }
        if (sc_y1 == (s32)g_dl_viewport_height - 1 && (s32)g_dl_viewport_height <= 1023) {
            sc_y1 = (s32)g_dl_viewport_height;
        }
        DL_EMIT_GLOBAL(
            G_SETSCISSOR | (((u16)(s32)((f32)rec_edge_lo_a * 4.0f) & F5_G_COORD_12BIT_MASK) << 12) | ((u16)(s32)((f32)rec_span_lo_b * 4.0f) & F5_G_COORD_12BIT_MASK),
            (((u16)(s32)((f32)sc_x1 * 4.0f) & F5_G_COORD_12BIT_MASK) << 12) | ((u16)(s32)((f32)sc_y1 * 4.0f) & F5_G_COORD_12BIT_MASK)
        );
    }

    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;

    if (F5_PTR(void, pCamArg->head) != 0) {
        if (coldtbl_ptr.pos_scale_en != 0) {
            s32 i;
            mem_zero_dcache(mtx, F5_MTX_BYTES);
            for (i = 0; i < 3; i++) {
                mtx[i][i] = matrix_scale_diagonal_block.matrix[i][i] * 0.03125f;
            }
            mtx[3][2] = 0.03125f;
            mtx[2][3] = matrix_scale_diagonal_block.matrix[2][3];
            rsp_matrix_pack((u8 *)ring_write_cursor, mtx);
            pc_gfx_tag_matrix((u32)ring_write_cursor & F5_SEG_ADDR_MASK, pc_mix_naboo_mtx_id((u32)dl_segment_count, 0x10000001U));
            bucket_ring_cursor = (u32)ring_write_cursor;
            ring_write_cursor += F5_MTX_BYTES;
        }
        rsp_matrix_pack((u8 *)ring_write_cursor, matrix_scale_diagonal_block.matrix);
        pc_gfx_tag_matrix((u32)ring_write_cursor & F5_SEG_ADDR_MASK, pc_mix_naboo_mtx_id((u32)dl_segment_count, 0x10000002U));
        {
            u8 *cur = (u8 *)ring_write_cursor;
            packed_proj_mtx_handle_w = (u32)cur;
            g_dl_parent_rsp_mtx_ptr = (u32)cur;
            g_dl_cur_rsp_mtx_ptr = 0;
            ring_write_cursor = (u32)(cur + F5_MTX_BYTES);
        }
        {
            f32 seg_v[16];
            f32 seg_p[16];
            s32 k;
            u32 cam_pass = g_pc_cam_pass_idx++;
            u32 cam_gen = pc_cam_cut_gen(cam_pass, (const f32 *)pCamArg->mtx);
            pc_build_cam_view_proj((const f32 *)pCamArg->mtx, matrix_scale_diagonal_block.matrix, seg_v, seg_p);
            g_pc_seg_cam_slot = pc_gfx_set_camera_segment(
                pc_mix_naboo_mtx_id((u32)dl_segment_count, (0x70000000U + cam_pass) ^ (cam_gen * 0x9E3779B9U)), seg_v, seg_p);
            for (k = 0; k < 12; k++) {
                g_pc_world_stack[0][k] = 0.0f;
            }
            g_pc_world_stack[0][0] = 1.0f;
            g_pc_world_stack[0][4] = 1.0f;
            g_pc_world_stack[0][8] = 1.0f;
            g_pc_world_depth = 0;
            g_pc_seg_split_active = 1;
            scene_node_meshpart_xform_walk(F5_PTR(XformSceneNode, pCamArg->head), pCamArg->mtx, 0, (XformCtx *)pCamArg);
            g_pc_seg_split_active = 0;
        }
    }

    dl_seg_record_table[dl_segment_count].rec_end = frame_seg_counter;
    sprite_render_dispatch((SpriteListRec *)pCamArg, 0);
    sprite_render_dispatch((SpriteListRec *)pCamArg, 1);
    dl_segment_count++;
    coldtbl_ptr.frame_counter++;
    if (coldtbl_ptr.frame_counter == 0) {
        coldtbl_ptr.frame_counter = 1;
    }
}

f32 vi_count_timing_ratio_delta(void) {
    u8 idx;
    f32 ratio;
    if (g_vi_prev_timestamp.prev == -1) {
        return 0.0f;
    }
    ratio = (f32)(u32)(g_vi_retrace_timestamp - g_vi_prev_timestamp.prev) / (f32)g_vi_ticks_per_frame;
    for (idx = 0; vi_frame_record_table.states[idx] != 5; idx++) {
    }
    if (vi_frame_record_table.flags[idx] - vi_frame_record_table.limit >= 2) {
        ratio += vi_time_ratio_sample() * 0.001f * (f32)(vi_frame_record_table.flags[idx] - vi_frame_record_table.limit);
    } else {
        ratio += vi_time_ratio_sample() * 0.001f;
    }
    return ratio;
}

Gfx *cblift_guarded_assign_site(Gfx *cur, MeshDesc *desc, F5_PTR_CELL(Gfx) *wm, u8 mode) {
    dl_cmd_state_block.slot_count = 0;
    dl_cmd_state_block.has_stamp_pair = 0;
    dl_cmd_state_block.mode_byte = mode;
    F5_PTR_STORE(&dl_cmd_state_block.self_ptr, DlCmdState, &dl_cmd_state_block);
    if (!(desc->flags & F5_OBJ_FLAG_STATIC_DL)) {
        s32 n;
        if (desc->render_flags & F5_RFLAG_LIT_STAMP_MASK) {
            n = 4;
            dl_cmd_state_block.has_stamp_pair = 1;
            dl_cmd_state_block.stamp_pair_u.pair[1] = 0;
            dl_cmd_state_block.stamp_pair_u.pair[0] = 0;
        } else {
            n = 2;
        }
        if (cur + n > F5_PTR_LOAD(wm, Gfx)) {
            s32 lane;
            DisplayListChunk *chunk;
            cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            cur->words.dl_arg_word = 0;
            lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            } else {
                DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
            cur = chunk->cmds;
        }
        dl_cmd_state_block.dl_start =(u32)( cur);
        cur += n;
        dl_cmd_state_block.cmd_buf_ptr =(u32)( dl_cmd_state_block.attr_buf);
    } else {
        if (cur >= F5_PTR_LOAD(wm, Gfx)) {
            s32 lane;
            DisplayListChunk *chunk;
            cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            cur->words.dl_arg_word = 0;
            lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            } else {
                DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
            cur = chunk->cmds;
        }
        dl_cmd_state_block.dl_start =(u32)( cur);
        cur++;
        dl_cmd_state_block.cmd_buf_ptr =(u32)( 0);
    }
    return cur;
}

void dl_matrix_cmd_pair_emit(MeshDesc *pMeshDesc) {
    s32 idx;
    s32 stride;
    u8 count;

    idx = 0;
    stride = 4;
    if (dl_cmd_state_block.mode_byte != 0) {
        stride = 2;
    }
    count = dl_cmd_state_block.slot_count;
    if (((void *)F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr)) != 0) {
        if (dl_cmd_state_block.has_stamp_pair != 0) {
            {
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start);
                _g[0].words.dl_cmd_word = F5_G_MW_STAMP_PAIR_LO;
                _g[0].words.dl_arg_word = dl_cmd_state_block.stamp_pair_u.pair[0];
            }
            {
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start);
                _g[1].words.dl_cmd_word = F5_G_MW_STAMP_PAIR_HI;
                _g[1].words.dl_arg_word = dl_cmd_state_block.stamp_pair_u.pair[1];
            }
            idx = 2;
        }
        if (!(pMeshDesc->render_flags & 4)) {
            dl_stream_chunk_copy(((void *)F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr)), count * 4, 3);
            {
                u32 _sz = (((count * 4) + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx;
                _g->words.dl_cmd_word = F5_G_DMA_NORM_BASE | (((count * 4) != 0) ? (_sz & F5_RSP_DMA_LEN_MASK) : 0);
                _g->words.dl_arg_word = 0;
            }
            dl_stream_chunk_copy(((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)), stride * count, 2);
            {
                u32 _sz = (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                Gfx *_g = (F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx) + 1;
                _g->words.dl_cmd_word = (dl_cmd_state_block.mode_byte ? F5_G_DMA_COL16_BASE : F5_G_DMA_COL32_BASE) |
                         (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) != 0) ? (_sz & F5_RSP_DMA_LEN_MASK) : 0);
                _g->words.dl_arg_word = count << 24;
            }
        } else {
            dl_stream_chunk_copy(((void *)F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr)), count, 3);
            {
                u32 _sz = ((count + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx;
                _g->words.dl_cmd_word = F5_G_DMA_NORM_BASE | ((count != 0) ? (_sz & F5_RSP_DMA_LEN_MASK) : 0);
                _g->words.dl_arg_word = 0;
            }
            dl_stream_chunk_copy(((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)), stride * count, 2);
            {
                u32 _sz = (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                Gfx *_g = (F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx) + 1;
                _g->words.dl_cmd_word = (dl_cmd_state_block.mode_byte ? F5_G_DMA_COL16_ALT : F5_G_DMA_COL32_ALT) |
                         (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) != 0) ? (_sz & F5_RSP_DMA_LEN_MASK) : 0);
                _g->words.dl_arg_word = count << 24;
            }
        }
        return;
    }
    dl_stream_chunk_copy(((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)), stride * count, 2);
    {
        u32 _sz = (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
        Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start);
        _g->words.dl_cmd_word = (dl_cmd_state_block.mode_byte ? F5_G_DMA_COL16_BASE : F5_G_DMA_COL32_BASE) |
                 (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) != 0) ? (_sz & F5_RSP_DMA_LEN_MASK) : 0);
        _g->words.dl_arg_word = (count | 0x80) << 24;
    }
}

static __inline__ const u16 *mesh_stream_u16(const u16 *arr, u32 idx) {
    return (const u16 *)((unsigned long)arr + (idx << 1));
}

static __inline__ const F5ColorRGBA *mesh_stream_rgba(const F5ColorRGBA *arr, u32 idx) {
    return &arr[idx];
}

static __inline__ s8 clamp_n16(u32 raw) {
    s16 sv = (s16) raw;
    if (sv < 0x100) {
        if (sv < -0x100) {
            return -0x80;
        }
        return (s8) ((raw << 16) >> 17);
    }
    return 0x7F;
}

static __inline__ s8 clamp_n8(s8 *p) {
    s8 v = *p;
    if (v < 0x40) {
        if (v < -0x3F) {
            return -0x80;
        }
        return (s8) (((u8) *p) << 1);
    }
    return 0x7F;
}

GfxThreadEntryLoop5 *dl_tri_quad_vertex_slot_emit(GfxThreadEntryLoop5 *pDlCursor, MeshSubDesc *pMat, u16 *pVertIdx, u16 *pNormIdx, void *pVertColorData, UvPair *pUvPairs, MeshDesc *pGeom, u32 *pMtxWords, u8 alphaFlagByte) {
    u8 vtx_slots[64];
    void *vtx_ptrs[16];
    u8 *norm_ptrs[16];
    u16 tmp_n1[32];
    u16 tmp_n2[32];
    u16 tmp_n3[32];
    union {
        u32 w;
        u8 b[4];
    } tri_idx;
    s32 base_idx;

    s32 n_verts;
    s32 arg8_v;
    s32 n_norms;
    u32 flags0;
    s32 n_norms_b;
    s32 has_alpha;
    s32 is_quad;
    s32 has_uv;
    s32 per_vtx_col;
    GfxThreadEntryLoop5 *dl_cur;
    s32 cmd_qwords;
    s32 i;

    flags0 = pMat->flags;
    arg8_v = alphaFlagByte;
    n_verts = 3;
    if (flags0 & 8) {
        n_verts = 4;
    }
    n_norms = 1;
    if (flags0 & F5_PRIM_FLAG_COL_OR_SHADE) {
        n_norms = n_verts;
    }

    pDlCursor = dl_vertex_slot_hash_lookup(pDlCursor, vtx_ptrs, vtx_slots, n_verts, pVertIdx, pGeom, pMtxWords);
    dl_cur = pDlCursor;

    {
        u8 **np = norm_ptrs;
        u8 *idx_p;
        s32 *base_p;
        n_norms_b = (u8) n_norms;
        idx_p = tri_idx.b;
        base_p = &base_idx;
        if ((dl_cmd_state_block.slot_count + n_norms_b) >= 0x41) {
            dl_matrix_cmd_pair_emit(pGeom);
            dl_cur = cblift_guarded_assign_site(pDlCursor, pGeom, pMtxWords, dl_cmd_state_block.mode_byte);
        }
        {
            /* [pc_port] Pack color byte offsets into w2 in big-endian N64 word order:
             * bits 31..24 = v3 (b[0]), 23..16 = v0 (b[1]), 15..8 = v1 (b[2]), 7..0 = v2 (b[3]).
             * Using the raw u8 b[4] union on little-endian x86-64 reversed the bytes and
             * permuted per-vertex colors across every quad and triangle. */
            s32 off = dl_cmd_state_block.slot_count * 4;
            u32 c0 = (u32)(u8)off;
            u32 c1 = (n_norms_b == 1) ? c0 : (u32)(u8)(off + 4);
            u32 c2 = (n_norms_b == 1) ? c0 : (u32)(u8)(off + 8);
            u32 c3 = (n_norms_b == 1 || n_norms_b == 3) ? c0 : (u32)(u8)(off + 12);
            (void)idx_p;
            tri_idx.w = (c3 << 24) | (c0 << 16) | (c1 << 8) | c2;
        }
        *base_p = dl_cmd_state_block.slot_count;

        {
        u32 no_norms = pGeom->flags & F5_OBJ_FLAG_STATIC_DL;
        is_quad = flags0 & 8;
        per_vtx_col = flags0 & F5_PRIM_FLAG_VTX_COLOR;
        has_uv = flags0 & 4;
        has_alpha = flags0 & 2;

        if (!no_norms) {
            u32 j = 0;
            while (j < (u32) n_norms_b) {
                u32 idx = j + dl_cmd_state_block.slot_count;
                if (!(pGeom->render_flags & 4)) {
                    *np = F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr) + (idx * 4);
                } else {
                    *np = F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr) + idx;
                }
                np++;
                if (pVertIdx[j] & F5_VTX_IDX_STAMP_BIT) {
                    dl_cmd_state_block.stamp_pair_u.pair[idx >> 5] |= 1U << (idx & 0x1F);
                }
                j++;
            }
        }
        }
    }

    pDlCursor = dl_cur;
    {
        s32 cur_215 = dl_cmd_state_block.slot_count;
        dl_cmd_state_block.slot_count = (u8) (n_norms_b + cur_215);
    }

    if (dl_cmd_cursor_b_pp.stride_half == 0) {
        if (pGeom->flags & 1) {
            s32 vbase = pGeom->verts;
            for (i = 0; i < n_verts; i++) {
                Vec3f *src = F5_PTR(Vec3f, vbase + ((pVertIdx[i] & F5_VTX_IDX_MASK) * 12));
                s16 *dst = (s16 *) vtx_ptrs[i];
                dst[0] = (s16) (s32) (src->x * 256.0f);
                dst[1] = (s16) (s32) (src->y * 256.0f);
                dst[2] = (s16) (s32) (src->z * 256.0f);
            }
        } else if (pGeom->flags & F5_PRIM_FLAG_DOUBLE_SIDED) {
            s32 vbase = pGeom->verts;
            for (i = 0; i < n_verts; i++) {
                c_memcpy(vtx_ptrs[i], F5_PTR(void, vbase + ((pVertIdx[i] & F5_VTX_IDX_MASK) * 6)), 6);
            }
        } else {
            s32 vbase = pGeom->verts;
            if (n_verts != 0) {
                u16 *vertIdxCur = pVertIdx;
                void **vp = vtx_ptrs;
                i = n_verts;
                do {
                    Unaligned8 *src = F5_PTR(Unaligned8, ((*vertIdxCur++ & F5_VTX_IDX_MASK) * 8) + vbase);
                    *(Unaligned8 *) *vp++ = *src;
                } while (--i != 0);
            }
        }
    } else {
        u16 *dst = (u16 *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base);
        for (i = 0; i < n_verts; i++) {
            dst[vtx_slots[i]] = pVertIdx[i] & F5_VTX_IDX_MASK;
        }
    }

    if (!(pGeom->flags & F5_OBJ_FLAG_STATIC_DL)) {
        u32 fc = pGeom->render_flags;
        if (!(fc & 4) && (flags0 & F5_PRIM_FLAG_LIT_NORMALS)) {
            u32 geom_flags = pGeom->flags;
            if (flags0 & F5_PRIM_FLAG_SMOOTH_SHADE) {
                if (geom_flags & 2) {
                    for (i = 0; i < n_verts; i++) {
                        Vec3f *src = F5_PTR(Vec3f, (pNormIdx[i] * 12) + pGeom->norms);
                        u8 slot = vtx_slots[i];
                        u8 *dst = norm_ptrs[i];
                        u32 nx = (u32) (s32) (src->x * 256.0f);
                        tmp_n1[0] = (u16) nx;
                        tmp_n1[1] = (u16) (s32) (src->y * 256.0f);
                        tmp_n1[2] = (u16) (s32) (src->z * 256.0f);
                        dst[0] = (u8) clamp_n16(nx);
                        dst[1] = (u8) clamp_n16(tmp_n1[1]);
                        dst[2] = (u8) clamp_n16(tmp_n1[2]);
                        dst[3] = (u8) (slot * 8);
                    }
                } else if (fc & F5_RFLAG_NORM_S8) {
                    for (i = 0; i < n_verts; i++) {
                        u16 nidx = pNormIdx[i];
                        u8 slot = vtx_slots[i];
                        s8 *src = F5_PTR(s8, (nidx * 3) + pGeom->norms);
                        u8 *dst = norm_ptrs[i];
                        dst[0] = (u8) clamp_n8(&src[0]);
                        dst[1] = (u8) clamp_n8(&src[1]);
                        dst[2] = (u8) clamp_n8(&src[2]);
                        dst[3] = (u8) (slot * 8);
                    }
                } else {
                    for (i = 0; i < n_verts; i++) {
                        u16 nidx = pNormIdx[i];
                        u8 slot = vtx_slots[i];
                        u16 *src = F5_PTR(u16, (nidx * 8) + pGeom->norms);
                        u8 *dst = norm_ptrs[i];
                        dst[0] = (u8) clamp_n16(src[0]);
                        dst[1] = (u8) clamp_n16(src[1]);
                        dst[2] = (u8) clamp_n16(src[2]);
                        dst[3] = (u8) (slot * 8);
                    }
                }
            } else {
                if (geom_flags & 2) {
                    Vec3f *src = F5_PTR(Vec3f, (*pNormIdx * 12) + pGeom->norms);
                    u8 slot = vtx_slots[0];
                    u8 *dst0;
                    u32 nx = (u32) (s32) (src->x * 256.0f);
                    tmp_n2[0] = (u16) nx;
                    tmp_n2[1] = (u16) (s32) (src->y * 256.0f);
                    tmp_n2[2] = (u16) (s32) (src->z * 256.0f);
                    dst0 = norm_ptrs[0];
                    dst0[0] = (u8) clamp_n16(nx);
                    dst0[1] = (u8) clamp_n16(tmp_n2[1]);
                    dst0[2] = (u8) clamp_n16(tmp_n2[2]);
                    dst0[3] = (u8) (slot * 8);
                } else if (fc & F5_RFLAG_NORM_S8) {
                    s8 *src = F5_PTR(s8, (*pNormIdx * 3) + pGeom->norms);
                    u8 slot = vtx_slots[0];
                    u8 *dst0 = norm_ptrs[0];
                    dst0[0] = (u8) clamp_n8(&src[0]);
                    dst0[1] = (u8) clamp_n8(&src[1]);
                    dst0[2] = (u8) clamp_n8(&src[2]);
                    dst0[3] = (u8) (slot * 8);
                } else {
                    u16 *src = F5_PTR(u16, (*pNormIdx * 8) + pGeom->norms);
                    u16 normX = src[0];
                    u8 slot = vtx_slots[0];
                    u8 *dst0 = norm_ptrs[0];
                    dst0[0] = (u8) clamp_n16(normX);
                    dst0[1] = (u8) clamp_n16(src[1]);
                    dst0[2] = (u8) clamp_n16(src[2]);
                    dst0[3] = (u8) (slot * 8);
                }
                if (per_vtx_col != 0) {
                    for (i = 1; i < n_verts; i++) {
                        *(Unaligned4 *) norm_ptrs[i] = *(Unaligned4 *) norm_ptrs[0];
                        norm_ptrs[i][3] = (u8) (vtx_slots[i] * 8);
                    }
                }
            }
        } else {
            for (i = 0; i < n_norms; i++) {
                u8 *dst = norm_ptrs[i];
                if (flags0 & F5_PRIM_FLAG_LIT_NORMALS) {
                    *dst = (u8) (vtx_slots[i] * 8);
                } else {
                    *dst = 0xFF;
                }
            }
        }
    }

    cmd_qwords = 2;
    if (has_uv != 0) {
        cmd_qwords = 4;
    }
    if ((u32) *pMtxWords < (u32) (dl_cur + cmd_qwords)) {
        s32 lane;
        F5_PTR_CELL(DisplayListChunk) *head_p;
        DisplayListChunk *chunk;
        ((u32 *)dl_cur)[0] = F5_G_CHUNK_LINK;
        *(u32 *)&dl_cur->force_bytes[4] = 0;
        lane = dl_arena_owner != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        head_p = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_head_ptr_slots[lane];
        if (F5_PTR_LOAD(head_p, DisplayListChunk) == NULL) {
            F5_PTR_STORE(head_p, DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
        pDlCursor = (GfxThreadEntryLoop5 *) chunk->cmds;
        *pMtxWords = (u32) &chunk->cmds[31];
    }

    {
        pDlCursor[1].words.dl_cmd_word_u32 = tri_idx.w;
        pDlCursor[0].words.vertex_slots_word_u32 = (((vtx_slots[0] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE) << 16) | ((vtx_slots[1] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE);
        {
            u32 w3_hi = ((vtx_slots[2] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE) << 16;
            u8 last_slot;
            pDlCursor[1].words.vertex_slots_word_u32 = w3_hi;
            if (is_quad != 0) {
                pDlCursor[0].words.dl_cmd_word_u32 = arg8_v | F5_G_QUAD_UNLIT_CMD;
                last_slot = vtx_slots[3];
            } else {
                pDlCursor[0].words.dl_cmd_word_u32 = arg8_v | G_TRI1;
                last_slot = vtx_slots[0];
            }
            pDlCursor[1].words.vertex_slots_word_u32 = w3_hi | ((last_slot * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE);
        }

        if (has_uv != 0) {
            InstRec *inst;
            u32 *uv_dst;
            u32 w0 = pDlCursor[0].words.dl_cmd_word_u32;
            pDlCursor[0].words.dl_cmd_word_u32 = w0 | F5_G_PRIM_TRI_NORM_BIT;
            inst = &((InstRec *)inst_rec_tbl)[((TriQuadTexMatEntry *)texmat_table)[(*(u16 *)&pMat->texmat_idx)].inst_idx];
            uv_dst = (u32 *) &pDlCursor[2];
            if (inst->flags & F5_TEX_FLAG_ENV_MAP) {
                pDlCursor[0].words.dl_cmd_word_u32 = w0 | F5_G_PRIM_TRI_SMOOTH_BIT;
                for (i = 0; i < n_verts; i++) {
                    s32 nidx = i & -((flags0 & F5_PRIM_FLAG_SMOOTH_SHADE) != 0);
                    s8 nx_b, ny_b, nz_b;
                    u8 slot = vtx_slots[i];
                    if (pGeom->flags & 2) {
                        Vec3f *src = F5_PTR(Vec3f, (*mesh_stream_u16(pNormIdx, (u32)nidx) * 12) + pGeom->norms);
                        u32 nx = (u32) (s32) (src->x * 256.0f);
                        tmp_n3[0] = (u16) nx;
                        tmp_n3[1] = (u16) (s32) (src->y * 256.0f);
                        tmp_n3[2] = (u16) (s32) (src->z * 256.0f);
                        nx_b = clamp_n16(nx);
                        ny_b = clamp_n16(tmp_n3[1]);
                        {
                            u32 r2 = tmp_n3[2];
                            s16 sv2 = (s16) r2;
                            if (sv2 < 0x100) {
                                if (sv2 >= -0x100) {
                                    nz_b = (s8) ((r2 << 16) >> 17);
                                } else {
                                    nz_b = -0x80;
                                }
                            } else {
                                nz_b = 0x7F;
                            }
                        }
                    } else if (pGeom->render_flags & F5_RFLAG_NORM_S8) {
                        s8 *src = F5_PTR(s8, (*mesh_stream_u16(pNormIdx, (u32)nidx) * 3) + pGeom->norms);
                        nx_b = clamp_n8(&src[0]);
                        ny_b = clamp_n8(&src[1]);
                        nz_b = clamp_n8(&src[2]);
                    } else {
                        u16 *src = F5_PTR(u16, (*mesh_stream_u16(pNormIdx, (u32)nidx) * 8) + pGeom->norms);
                        u16 normX = src[0];
                        nx_b = clamp_n16(normX);
                        ny_b = clamp_n16(src[1]);
                        nz_b = clamp_n16(src[2]);
                    }
                    /* [pc_port] Pack env-map (nx, ny, nz, slot*8) in N64 big-endian word order
                     * so calcST's (params[i+4] & 0xFF) reads slot*8 on little-endian hosts. */
                    *uv_dst++ = ((u32)(u8)nx_b << 24) | ((u32)(u8)ny_b << 16) | ((u32)(u8)nz_b << 8) | (u32)(u8)(slot * 8);
                }
            } else if (inst->flags & F5_TEX_FLAG_RAW_UV) {
                for (i = 0; i < n_verts; i++) {
                    uv_dst[i] = ((u32) pUvPairs[i].tex_u << 16) | (u16) pUvPairs[i].tex_v;
                }
            } else {
                f32 us = (f32) (inst->w - 1) * FX_INV_128;
                f32 vs = (f32) (inst->h - 1) * FX_INV_128;
                for (i = 0; i < n_verts; i++) {
                    s16 *uv = &pUvPairs[i].tex_v;
                    u32 u = (u32) ((f32) uv[-1] * us) << 16;
                    *uv_dst++ = u | ((u32) ((f32) uv[0] * vs) & F5_U16_MASK);
                }
            }
        }
    }

    pDlCursor += cmd_qwords;
    {
        u16 *col16 = (u16 *) ((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)) + base_idx;
        u32 *col32 = (u32 *) ((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)) + base_idx;
        if (has_alpha != 0) {
            u32 *src = (u32 *) pVertColorData;
            col32[0] = src[0];
            if (per_vtx_col != 0) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = src[i];
                }
            } else if (flags0 & F5_PRIM_FLAG_SMOOTH_SHADE) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = col32[0];
                }
            }
        } else if (dl_cmd_state_block.mode_byte != 0) {
            u8 *src = (u8 *) pVertColorData;
            col16[0] = (u16) (((src[0] >> 3) << 11) | ((src[1] >> 2) << 5) | (src[2] >> 3));
            if (per_vtx_col != 0) {
                for (i = 1; i < n_verts; i++) {
                    u8 *c = src + (i * 4);
                    col16[i] = (u16) (((c[0] >> 3) << 11) | ((c[1] >> 2) << 5) | (c[2] >> 3));
                }
            } else if (flags0 & F5_PRIM_FLAG_SMOOTH_SHADE) {
                for (i = 1; i < n_verts; i++) {
                    col16[i] = col16[0];
                }
            }
        } else {
            /* [pc_port] pVertColorData is linear RGBA bytes [R,G,B,A]; on little-endian
             * hosts byte 3 (alpha) is bits 31..24 (0xFF000000U), not bits 7..0 (0xFF). */
            u32 *src = (u32 *) pVertColorData;
            col32[0] = src[0] | 0xFF000000U;
            if (per_vtx_col != 0) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = src[i] | 0xFF000000U;
                }
            } else if (flags0 & F5_PRIM_FLAG_SMOOTH_SHADE) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = col32[0];
                }
            }
        }
    }
    return pDlCursor;
}

#define DL_CHECK_CUR_WM(cur, wm) \
    if ((cur) >= *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        (cur)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk, _chunk); \
        (cur) = _chunk->cmds; \
    }
Gfx *dl_mesh_prim_emit(Gfx *cur, MeshSubDesc *desc, HobNode *geom_ctx, u32 *prev_mode_cell, F5_PTR_CELL(Gfx) *wm) {
    F5ColorRGBA clr_buf[16];
    u16 vtx_buf[32];
    u16 nrm_buf[32];
    F5ColorRGBA aux_buf[16];
    MeshSubDesc emit_desc;
    u32 odd_tail;
    u32 layout = desc->layout;
    u16 *vtx_stream = (u16 *)((u8 *)desc + ((layout >> 16) & 0xFC));
    u16 *nrm_stream = (u16 *)((u8 *)desc + ((layout & 0xFC0) >> 4));
    F5ColorRGBA *clr_stream = (F5ColorRGBA *)((u8 *)desc + ((layout >> 10) & 0xFC));
    F5ColorRGBA *aux_stream = (F5ColorRGBA *)((u32 *)desc + (layout & 0x3F));
    u32 flags;
    u32 n_verts;
    u32 limit;
    u32 i;
    s32 batch_cnt;

    if ((*prev_mode_cell ^ desc->flags) & F5_PRIM_FLAG_DOUBLE_SIDED) {
        DL_CHECK_CUR_WM(cur, wm);
        if (desc->flags & F5_PRIM_FLAG_DOUBLE_SIDED) {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
            _p->words.dl_arg_word = F5_G_CLR_CULL_BACK;
        } else {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_SETGEOMETRYMODE;
            _p->words.dl_arg_word = F5_G_CULL_BACK_BIT;
        }
    }
    if (desc->flags & 2) {
        if (!(geom_ctx->flags & F5_OBJ_FLAG_NO_FOG) && coldtbl_ptr.alt_othermode_en != 0) {
            DL_CHECK_CUR_WM(cur, wm);
            {
                Gfx *_p = cur++;
                _p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                _p->words.dl_arg_word = clr_stream->a;
            }
        }
    }
    *prev_mode_cell = desc->flags;
    flags = desc->flags;
    if (flags & F5_PRIM_FLAG_QUAD_STRIP) {
        n_verts = ((MeshSubDescHdr *)desc)->vert_count;
        emit_desc.flags = flags | 8;
        emit_desc.texmat_idx = desc->texmat_idx;
        batch_cnt = (((n_verts + 1) >> 1) - 1) & F5_U8_MASK;
        vtx_buf[0] = vtx_stream[0];
        clr_buf[0] = clr_stream[0];
        if (flags & F5_PRIM_FLAG_LIT_NORMALS) {
            nrm_buf[0] = nrm_stream[0];
        }
        if (desc->flags & 4) {
            aux_buf[0] = aux_stream[0];
        }
        for (i = 0; i < (n_verts & 0xFFFE); i += 2) {
                vtx_buf[1] = *mesh_stream_u16(vtx_stream, i + 1);
                vtx_buf[2] = *mesh_stream_u16(vtx_stream, i + 2);
                vtx_buf[3] = *mesh_stream_u16(vtx_stream, i + 3);
                if (desc->flags & F5_PRIM_FLAG_VTX_COLOR) {
                    clr_buf[1] = *mesh_stream_rgba(clr_stream, i + 1);
                    clr_buf[2] = *mesh_stream_rgba(clr_stream, i + 2);
                    clr_buf[3] = *mesh_stream_rgba(clr_stream, i + 3);
                }
                if ((desc->flags & F5_PRIM_FLAG_SMOOTH_LIT) == F5_PRIM_FLAG_SMOOTH_LIT) {
                    nrm_buf[1] = *mesh_stream_u16(nrm_stream, i + 1);
                    nrm_buf[2] = *mesh_stream_u16(nrm_stream, i + 2);
                    nrm_buf[3] = *mesh_stream_u16(nrm_stream, i + 3);
                }
                if (desc->flags & 4) {
                    aux_buf[1] = *mesh_stream_rgba(aux_stream, i + 1);
                    aux_buf[2] = *mesh_stream_rgba(aux_stream, i + 2);
                    aux_buf[3] = *mesh_stream_rgba(aux_stream, i + 3);
                }
                cur = dl_tri_quad_vertex_slot_emit(cur, &emit_desc, vtx_buf, nrm_buf, clr_buf, aux_buf, geom_ctx, wm, batch_cnt);
                batch_cnt = 0;
        }
        if (n_verts & 1) {
            vtx_buf[1] = *mesh_stream_u16(vtx_stream, n_verts);
            vtx_buf[2] = *mesh_stream_u16(vtx_stream, n_verts + 1);
            if (desc->flags & F5_PRIM_FLAG_VTX_COLOR) {
                clr_buf[1] = *mesh_stream_rgba(clr_stream, n_verts);
                clr_buf[2] = *mesh_stream_rgba(clr_stream, n_verts + 1);
            }
            if ((desc->flags & F5_PRIM_FLAG_SMOOTH_LIT) == F5_PRIM_FLAG_SMOOTH_LIT) {
                nrm_buf[1] = *mesh_stream_u16(nrm_stream, n_verts);
                nrm_buf[2] = *mesh_stream_u16(nrm_stream, n_verts + 1);
            }
            if (desc->flags & 4) {
                aux_buf[1] = *mesh_stream_rgba(aux_stream, n_verts);
                aux_buf[2] = *mesh_stream_rgba(aux_stream, n_verts + 1);
            }
            cur = dl_tri_quad_vertex_slot_emit(cur, desc, vtx_buf, nrm_buf, clr_buf, aux_buf, geom_ctx, wm, 0);
        }
        return cur;
    } else {
        return dl_tri_quad_vertex_slot_emit(cur, desc, vtx_stream, nrm_stream, clr_stream, aux_stream, geom_ctx, wm, 0);
    }
}

#define DL_CHECK_CUR1(cur) \
    { \
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
        if ((cur) >= F5_PTR_LOAD(_wm, Gfx)) { \
            s32 _lane; \
            DisplayListChunk *_chunk; \
            (cur)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
            (cur)->words.dl_arg_word = 0; \
            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
            _chunk = dl_chunk_pop(); \
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
                _chunk->prev = (F5Ptr32)0; \
            } else { \
                DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
                _tail->next = (F5Ptr32)(u32)_chunk; \
                _chunk->prev = (F5Ptr32)(u32)_tail; \
            } \
            _chunk->next = (F5Ptr32)0; \
            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]); \
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk, _chunk); \
            (cur) = _chunk->cmds; \
        } \
    }
Gfx *dl_chunk_light_chain_emit(Gfx *cur, MeshDesc *desc) {
    u8 is_lit = (desc->render_flags & F5_RFLAG_LIT_STAMP_MASK) != 0;
    s32 span_base;
    s32 row_iter;
    s32 loop_idx;
    LightRecord *rec;
    LightRecord *batch_base;
    LightNode *node;

    if (tier0_bucket_ptr.ptr == 0 || tier0_bucket_ptr.count >= 10) {
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        DisplayListChunk *chunk = dl_chunk_pop();
        F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *tbl = (F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *)dl_lane_b_chunk_head_ptrs;
        F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *head_pp = &tbl[lane];
        DisplayListChunk *old_head;
        if (F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) != 0) {
            F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk)->prev = (F5Ptr32)(u32)chunk;
        }
        old_head = F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk);
        tier0_bucket_ptr.ptr = (u32)chunk->cmds;
        tier0_bucket_ptr.count = 0;
        F5_PTR_STORE(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, chunk);
        chunk->next = (F5Ptr32)(u32)old_head;
    }

    node = F5_PTR(struct LightNode, desc->light_list);
    span_base = 0;
    row_iter = 0;
    loop_idx = 0;
    batch_base = &F5_PTR(LightRecord, tier0_bucket_ptr.ptr)[tier0_bucket_ptr.count];
    rec = batch_base;

    do {
        if (node != 0) {
            do {
                if (row_iter >= 24) {
                    goto done;
                }
                if (!(desc->render_flags & F5_RFLAG_LIGHT_PASS_TWO) || loop_idx != 1) {
                    if (tier0_bucket_ptr.count >= 10) {
                        Gfx *p;
                        u32 cmd_w0;
                        u32 span_bytes;
                        s32 lane;
                        DisplayListChunk *chunk;
                        F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *head_pp;
                        DisplayListChunk *old_head;
                        DL_CHECK_CUR1(cur);
                        p = cur++;
                        cmd_w0 = (((span_base * 24 + F5_RSP_LIGHT_DMEM_BASE) & F5_G_COORD_12BIT_MASK) << 8) | F5_G_DMA_LIGHT_DATA;
                        p->words.dl_cmd_word = cmd_w0;
                        span_bytes = (row_iter - span_base) * 24;
                        {
                            u32 masked = (span_bytes & F5_RSP_DMA_ALIGN8_MASK) - 1;
                            if (span_bytes != 0) {
                                p->words.dl_cmd_word = cmd_w0 | (masked & F5_RSP_DMA_LEN_MASK);
                            }
                        }
                        p->words.dl_arg_word = (row_iter << 24) | ((u32)batch_base & F5_SEG_ADDR_MASK);
                        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                        chunk = dl_chunk_pop();
                        head_pp = (F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *)&dl_lane_b_chunk_head_ptrs[lane];
                        if (F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) != 0) {
                            F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk)->prev = (F5Ptr32)(u32)chunk;
                        }
                        old_head = F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk);
                        tier0_bucket_ptr.ptr = (u32)chunk->cmds;
                        tier0_bucket_ptr.count = 0;
                        F5_PTR_STORE(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, chunk);
                        chunk->next = (F5Ptr32)(u32)old_head;
                        batch_base = (LightRecord *)chunk->cmds;
                        rec = batch_base;
                        span_base = row_iter;
                    }
                    rsp_light_record_pack(rec, node, is_lit);
                    rec++;
                    row_iter++;
                    tier0_bucket_ptr.count++;
                }
                node = F5_PTR(LightNode, node->next);
            } while (node != 0);
        }
        node = (LightNode *)g_dl_segment_light_list;
        loop_idx++;
    } while (loop_idx < 2);
done:

    if (row_iter > 0) {
        Gfx *p;
        u32 cmd_w0;
        u32 span_bytes;
        DL_CHECK_CUR1(cur);
        p = cur++;
        cmd_w0 = (((span_base * 24 + F5_RSP_LIGHT_DMEM_BASE) & F5_G_COORD_12BIT_MASK) << 8) | F5_G_DMA_LIGHT_DATA;
        p->words.dl_cmd_word = cmd_w0;
        span_bytes = (row_iter - span_base) * 24;
        {
            u32 masked = (span_bytes & F5_RSP_DMA_ALIGN8_MASK) - 1;
            if (span_bytes != 0) {
                p->words.dl_cmd_word = cmd_w0 | (masked & F5_RSP_DMA_LEN_MASK);
            }
        }
        p->words.dl_arg_word = (row_iter << 24) | ((u32)batch_base & F5_SEG_ADDR_MASK);
    } else {
        Gfx *p;
        DL_CHECK_CUR1(cur);
        p = cur++;
        p->words.dl_cmd_word = F5_G_DMA_LIGHT_HDR;
        p->words.dl_arg_word = 0;
    }
    return cur;
}

void rsp_light_record_pack(void *pLightPack_v, void *pLightSrc_v, u8 packDirFlagByte) {
    LightPack *pLightPack = (LightPack *)pLightPack_v;
    RspLightSource *pLightSrc = (RspLightSource *)pLightSrc_v;
    switch (pLightSrc->enabled) {
    case F5_LIGHT_AMBIENT:
        pLightPack->l.type = 0;
        break;
    case F5_LIGHT_DIRECTIONAL:
        pLightPack->l.type = 1;
        pLightPack->l.prim_dir_x = (s16)(pLightSrc->prim_dir[0] * 32767.0f);
        pLightPack->l.prim_dir_y = (s16)(pLightSrc->prim_dir[1] * 32767.0f);
        pLightPack->l.prim_dir_z = (s16)(pLightSrc->prim_dir[2] * 32767.0f);
        pLightPack->l.reserved6 = 0;
        if (packDirFlagByte != 0) {
            pLightPack->l.dx = (s16)(pLightSrc->sec_dir[0] * 32767.0f);
            pLightPack->l.dy = (s16)(pLightSrc->sec_dir[1] * 32767.0f);
            pLightPack->l.dz = (s16)(pLightSrc->sec_dir[2] * 32767.0f);
            pLightPack->l.reservedE = 0;
        }
        break;
    case F5_LIGHT_POINT:
    case F5_LIGHT_POINT_OMNI:
        pLightPack->l.type = (pLightSrc->enabled == 5) ? 4 : 3;
        pLightPack->l.prim_dir_x = (s16)(pLightSrc->prim_dir[0] * 256.0f);
        pLightPack->l.prim_dir_y = (s16)(pLightSrc->prim_dir[1] * 256.0f);
        pLightPack->l.prim_dir_z = (s16)(pLightSrc->prim_dir[2] * 256.0f);
        pLightPack->l.reserved6 = 0;
        if (packDirFlagByte != 0) {
            pLightPack->l.dx = (s16)(pLightSrc->sec_dir[0] * 256.0f);
            pLightPack->l.dy = (s16)(pLightSrc->sec_dir[1] * 256.0f);
            pLightPack->l.dz = (s16)(pLightSrc->sec_dir[2] * 256.0f);
            pLightPack->l.reservedE = 0;
        }
        pLightPack->l.atten = (u32)(-65536.0f / pLightSrc->atten_range);
        break;
    }
    pLightPack->l.red = (u8)(u32)(pLightSrc->col[0] * 255.0f);
    pLightPack->l.green = (u8)(u32)(pLightSrc->col[1] * 255.0f);
    pLightPack->l.blue = (u8)(u32)(pLightSrc->col[2] * 255.0f);
}

Gfx *rsp_render_state_block_build(Gfx *cur, u32 flags, u8 *out_ff, u8 *out_7f) {
    u32 set_bits;
    u32 clr_bits;

    {
        Gfx *_p = cur++;
        set_bits = 0;
        clr_bits = 0;
        _p->words.dl_cmd_word = G_RDPPIPESYNC;
        _p->words.dl_arg_word = 0;
    }

    if (flags & F5_RM_FLAG_PERSP) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_PERSP;
            _p->words.dl_arg_word = 0;
        }
        set_bits = F5_G_GEOM_PERSP_BIT;
    } else {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_PERSP;
            _p->words.dl_arg_word = F5_G_PERSP_ENABLE;
        }
        clr_bits = F5_G_GEOM_PERSP_BIT;
    }

    if (!(flags & F5_RM_FLAG_NO_TLUT)) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_TLUT;
            _p->words.dl_arg_word = F5_G_TLUT_EN_RGBA16;
        }
    } else {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_TLUT;
            _p->words.dl_arg_word = 0;
        }
    }

    if (flags & F5_RM_FLAG_ZBUF_UPD) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_ZMODE;
            _p->words.dl_arg_word = 4;
        }
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_SETPRIMDEPTH;
            _p->words.dl_arg_word = (u32)F5_BE_SUBWORD_U16(g_dl_prim_depth_word, g_dl_prim_depth_z) << 16;
        }
        clr_bits |= 1;
    } else {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_ZMODE;
            _p->words.dl_arg_word = 0;
        }
        set_bits |= 1;
    }

    {
        u32 idx_a = flags & F5_RM_FLAG_BLEND_A_MASK;
        u32 operandA = (idx_a != 0) ? render_state_operand_sel_tbl_a[(idx_a >> 22) - 1] : coldtbl_ptr.othermode_def_a;
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_BLEND_A;
            _p->words.dl_arg_word = operandA;
        }
    }

    {
        u32 idx_b = flags & F5_RM_FLAG_BLEND_B_MASK;
        u32 operandB = (idx_b != 0) ? render_state_operand_sel_tbl_b[(idx_b >> 25) - 1] : coldtbl_ptr.othermode_def_b;
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_OTHERMODE_BLEND_B;
            _p->words.dl_arg_word = operandB;
        }
    }

    if (!(flags & F5_OBJ_FLAG_NO_FOG) && coldtbl_ptr.alt_othermode_en != 0) {
        set_bits |= F5_OBJ_FLAG_NO_FOG;
        tex_state_id_edc = F5_TEX_STATE_ALT_2CYCLE;
    } else {
        clr_bits |= F5_OBJ_FLAG_NO_FOG;
        tex_state_id_edc = 1;
    }

    if (set_bits != 0) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_SETGEOMETRYMODE;
            _p->words.dl_arg_word = set_bits;
        }
    }
    if (clr_bits != 0) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
            _p->words.dl_arg_word = ~clr_bits;
        }
    }

    switch (flags & F5_RM_FLAG_CULL_MODE_MASK) {
    case F5_RENDER_AA_FULL:
        coldtbl_ptr.othermode_state = 1;
        break;
    case F5_RENDER_AA_REDUCED:
        coldtbl_ptr.othermode_state = 2;
        break;
    case F5_RENDER_AA_OFF:
        coldtbl_ptr.othermode_state = 0;
        break;
    default:
        coldtbl_ptr.othermode_state = coldtbl_ptr.default_othermode_state;
        break;
    }

    *out_7f = 0x7F;
    *out_ff = 0xFF;
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = F5_G_MW_MODRGBA;
        _p->words.dl_arg_word = F5_RGBA_WHITE;
        g_dl_tex_cur_fmt = -1;
        g_dl_modrgba_reset_latch = 0;
    }
    return cur;
}

#define DL_CHECK_CUR_N_WM(cur, n, wm) \
    if ((cur) + (n) >= *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_CELL(DisplayListChunk) *_slot; \
        (cur)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[_lane]; \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(_slot, DisplayListChunk, _chunk); \
        (cur) = _chunk->cmds; \
    }
Gfx *bucket_dl_emit(Gfx *cur, u16 mat_idx, u32 mode_flags, u32 emit_opts, u8 *memo_a, u8 *memo_b, u32 passthru_b, F5_PTR_CELL(Gfx) *wm, s32 pass_hi) {
    DL_CHECK_CUR_N_WM(cur, 1, wm);
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = 0;
        _p->words.dl_arg_word = 0;
    }
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = F5_G_PIPE_MAT_TAG;
        _p->words.dl_arg_word = mat_idx | (pass_hi << 16);
    }
#ifdef PC_PORT
    /* PC_PORT: Reject out-of-bounds mat_idx before indexing texmat_table[mat_idx]. On N64,
     * reading past texmat_table stays in KSEG0 RDRAM without faulting; on x86-64, an OOB
     * mat_idx (such as 0xFFFF) reads into unused inst_rec_tbl (0xFFFFFFFF -> flags&1,
     * mat_id=0xFFFF) and crashes in coldtbl_find_instance(). */
    if (mat_idx < coldtbl_ptr.texmat_count && (((TexMatEntryBucketDlEmit *)texmat_table)[mat_idx].flags & 1) && !(emit_opts & 4)) {
#else
    if ((((TexMatEntryBucketDlEmit *)texmat_table)[mat_idx].flags & 1) && !(emit_opts & 4)) {
#endif
        cur = dl_instance_material_state_emit(cur, ((TexMatEntryBucketDlEmit *)texmat_table)[mat_idx].mat_id, emit_opts, passthru_b, wm, 0);
        if (*memo_a != tex_state_id_edc || *memo_b != dl_tex_blend_mode) {
            cur = rsp_othermode_cond_write(cur, mode_flags, emit_opts, wm);
            *memo_a = tex_state_id_edc;
            *memo_b = dl_tex_blend_mode;
        }
    } else {
        dl_tex_blend_mode = 0;
        if (*memo_a != tex_state_id_edc || *memo_b != 0) {
            DL_CHECK_CUR_N_WM(cur, 0, wm);
            {
                Gfx *_p = cur++;
                _p->words.dl_cmd_word = F5_G_OTHERMODE_ALPHA;
                _p->words.dl_arg_word = 0;
            }
            cur = rsp_othermode_cond_write(cur, mode_flags, emit_opts, wm);
            *memo_a = tex_state_id_edc;
            *memo_b = 0;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SETCOMBINE_SHADE_HI;
            _p->words.dl_arg_word = F5_G_SETCOMBINE_SHADE_LO;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_TEXTURE;
            _p->words.dl_arg_word = 0;
        }
        g_dl_tex_cur_fmt = -1;
        if (g_dl_modrgba_reset_latch != 0) {
            DL_CHECK_CUR_N_WM(cur, 0, wm);
            {
                Gfx *_p = cur++;
                _p->words.dl_cmd_word = F5_G_MW_MODRGBA;
                _p->words.dl_arg_word = F5_RGBA_WHITE;
            }
            g_dl_modrgba_reset_latch = 0;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_MW_TEXSUBDL;
            _p->words.dl_arg_word = 0;
        }
    }
    return cur;
}

#define DL_EMIT_CUR(cur, w0v, w1v) \
    { \
        Gfx *_p = (cur)++; \
        _p->words.dl_cmd_word = (w0v); \
        _p->words.dl_arg_word = (w1v); \
    }
Gfx *material_stamp_pair_emit(Gfx *cur, u16 mat_idx, u32 mode_flags, u32 emit_opts, u8 *state_memo, u32 passthru_b, F5_PTR_CELL(Gfx) *wm, s32 pass_hi) {
    emit_opts |= 1;
    DL_CHECK_CUR_N_WM(cur, 1, wm);
    DL_EMIT_CUR(cur, 0, 0);
    DL_EMIT_CUR(cur, F5_G_PIPE_MAT_TAG, mat_idx | (pass_hi << 16));
#ifdef PC_PORT
    /* PC_PORT: Reject out-of-bounds mat_idx before indexing texmat_table[mat_idx], logging
     * the first few occurrences so any remaining OOB material caller is immediately visible
     * in pcport_stderr.log instead of faulting in coldtbl_find_instance(). */
    if (mat_idx >= coldtbl_ptr.texmat_count) {
        static int s_oob_mat_logs = 0;
        if (s_oob_mat_logs < 16) {
            s_oob_mat_logs++;
            fprintf(stderr, "[dl_renderer] WARN OOB material_stamp_pair_emit mat_idx=0x%04x >= texmat_count=%u mode=0x%08x opts=0x%x\n",
                    (unsigned)mat_idx, (unsigned)coldtbl_ptr.texmat_count, (unsigned)mode_flags, (unsigned)emit_opts);
        }
    }
    if (mat_idx < coldtbl_ptr.texmat_count && (((TexMatEntryMaterialStampPairEmit *)texmat_table)[mat_idx].flags & 1) && !(emit_opts & 4)) {
#else
    if ((((TexMatEntryMaterialStampPairEmit *)texmat_table)[mat_idx].flags & 1) && !(emit_opts & 4)) {
#endif
        cur = dl_instance_material_state_emit(cur, ((TexMatEntryMaterialStampPairEmit *)texmat_table)[mat_idx].mat_id, emit_opts, passthru_b, wm, 0);
        if (*state_memo != tex_state_id_edc) {
            cur = rsp_othermode_state_write(cur, mode_flags, emit_opts, wm);
            *state_memo = tex_state_id_edc;
        }
    } else {
        if (!(tex_state_id_edc & F5_TEX_STATE_ALT_BIT)) {
            tex_state_id_edc = 1;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        DL_EMIT_CUR(cur, F5_G_OTHERMODE_ALPHA, 0);
        if (*state_memo != tex_state_id_edc) {
            cur = rsp_othermode_state_write(cur, mode_flags, emit_opts, wm);
            *state_memo = tex_state_id_edc;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        if (!(mode_flags & F5_OBJ_FLAG_NO_FOG) && coldtbl_ptr.alt_othermode_en != 0) {
            DL_EMIT_CUR(cur, F5_G_SETCOMBINE_SHADE_HI, F5_G_SETCOMBINE_ALT_LO);
        } else {
            DL_EMIT_CUR(cur, F5_G_SETCOMBINE_SHADE_HI, F5_G_SETCOMBINE_SHADE_LO);
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        DL_EMIT_CUR(cur, G_TEXTURE, 0);
        g_dl_tex_cur_fmt = -1;
        if (g_dl_modrgba_reset_latch != 0) {
            DL_CHECK_CUR_N_WM(cur, 0, wm);
            DL_EMIT_CUR(cur, F5_G_MW_MODRGBA, F5_RGBA_WHITE);
            g_dl_modrgba_reset_latch = 0;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        DL_EMIT_CUR(cur, F5_G_MW_TEXSUBDL, 0);
    }
    return cur;
}

extern F5Ptr32 palette_table;

#define PC_SEAMLESS_POOL_PHYS_BASE  0x00A00000U
#define PC_SEAMLESS_POOL_VA_BASE    0x80A00000U
#define PC_SEAMLESS_POOL_SIZE       0x00600000U /* 6 MiB scratch RDRAM above 8 MiB guest heap */
#define PC_SEAMLESS_MAX_TILES       128
#define PC_SEAMLESS_MAX_CACHE       32
#define PC_SEAMLESS_CHUNK_W_16      44          /* pad_w<=48, pad_h<=42 -> <=2016 texels (4032 B <= 4096 B TMEM) */
#define PC_SEAMLESS_CHUNK_H_16      40
#define PC_SEAMLESS_CHUNK_W_32      28          /* pad_w<=32, pad_h<=30 -> <=960 texels (3840 B <= 4096 B TMEM) */
#define PC_SEAMLESS_CHUNK_H_32      28
#define PC_SEAMLESS_CHUNK_W_DUAL    28          /* tile0 RGBA16 <=1920 B (tmem 0..239) + tile1 I8 <=960 B (tmem 256..375) */
#define PC_SEAMLESS_CHUNK_H_DUAL    28

typedef struct {
    u8  valid;
    u8  fmt;
    u8  aux_fmt;    /* 0=none, 4=MIP_FMT4 (I4), 5=MIP_FMT5 (I8) */
    u8  flip_x;
    u8  flip_y;
    u8  is_rgba32;
    s16 cols;
    s16 rows;
    u16 tw;
    u16 th;
    u32 first_tex;
    u32 last_tex;
    u32 hash;
    u32 pool_off;
    u32 pool_bytes;
    u32 last_use;
} PcSeamlessCacheEntry;

static PcSeamlessCacheEntry g_pc_seamless_cache[PC_SEAMLESS_MAX_CACHE];
static u32 g_pc_seamless_bump_off = 0;
static u32 g_pc_seamless_use_seq = 0;

static s32 pc_round_f32(f32 v) {
    f32 x = v + 0.5f;
    s32 i = (s32)x;
    return (x < (f32)i) ? (i - 1) : i;
}

static void pc_dl_ensure_space(s32 needed) {
    Gfx *cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
    if (cur + needed >= F5_PTR_LOAD(wm, Gfx)) {
        s32 lane;
        DisplayListChunk *chunk;
        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
        cur->words.dl_arg_word = 0;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == NULL) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], Gfx);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], Gfx, (Gfx *)chunk);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, chunk->cmds);
    }
}

static u16 pc_seamless_sample_16(
    u32 fmt, const u32 *tex_offs, const u32 *pal_offs,
    s32 cols, s32 tw, s32 th, s32 stride_px, s32 gx, s32 gy)
{
    s32 scol = gx / tw;
    s32 srow = gy / th;
    s32 lx = gx - scol * tw;
    s32 ly = gy - srow * th;
    s32 tidx = srow * cols + scol;
    const u8 *src8 = F5_PTR(const u8, tex_offs[tidx]);
    if (fmt == F5_TEX_FMT_RGBA16) {
        s32 swiz = (ly & 1) ? 2 : 0;
        const u16 *src16 = (const u16 *)src8;
        return src16[ly * stride_px + (lx ^ swiz)];
    } else if (fmt == F5_TEX_FMT_CI8) {
        s32 swiz = (ly & 1) ? 4 : 0;
        u8 ci = src8[ly * stride_px + (lx ^ swiz)];
        const u16 *pal = F5_PTR(const u16, pal_offs[tidx]);
        return pal[ci];
    } else { /* F5_TEX_FMT_CI4 */
        s32 swiz = (ly & 1) ? 4 : 0;
        s32 stride_b = stride_px >> 1;
        u8 b = src8[ly * stride_b + ((lx >> 1) ^ swiz)];
        u8 ci = (lx & 1) ? (b & 0x0FU) : (b >> 4);
        const u16 *pal = F5_PTR(const u16, pal_offs[tidx]);
        return pal[ci];
    }
}

static u32 pc_seamless_sample_32(
    const u32 *tex_offs, s32 cols, s32 tw, s32 th, s32 stride_px, s32 gx, s32 gy)
{
    s32 scol = gx / tw;
    s32 srow = gy / th;
    s32 lx = gx - scol * tw;
    s32 ly = gy - srow * th;
    s32 tidx = srow * cols + scol;
    s32 swiz = (ly & 1) ? 2 : 0;
    const u32 *src32 = F5_PTR(const u32, tex_offs[tidx]);
    return src32[ly * stride_px + (lx ^ swiz)];
}

static u8 pc_seamless_sample_aux_i8(
    u32 aux_fmt, const u32 *tex_offs, u32 aux_offset,
    s32 cols, s32 tw, s32 th, s32 aux_stride_px, s32 gx, s32 gy)
{
    s32 scol = gx / tw;
    s32 srow = gy / th;
    s32 lx = gx - scol * tw;
    s32 ly = gy - srow * th;
    s32 tidx = srow * cols + scol;
    s32 swiz = (ly & 1) ? 4 : 0;
    const u8 *src8 = F5_PTR(const u8, tex_offs[tidx] + aux_offset);
    if (aux_fmt == F5_TEX_FMT_I4) {
        s32 stride_b = aux_stride_px >> 1;
        u8 b = src8[ly * stride_b + ((lx >> 1) ^ swiz)];
        u8 n = (lx & 1) ? (b & 0x0FU) : (b >> 4);
        return (u8)((n << 4) | n);
    }
    return src8[ly * aux_stride_px + (lx ^ swiz)];
}

static u32 pc_seamless_hash_u32_samples(u32 hash, u32 va, u32 byte_len) {
    u32 nwords = byte_len >> 2;
    const u32 *p = F5_PTR(const u32, va);
    if (nwords == 0) return hash;
    for (u32 k = 0; k < 8; k++) {
        u32 idx = (nwords <= 8) ? (k % nwords) : ((k * (nwords - 1)) / 7);
        hash = (hash ^ p[idx]) * 16777619U;
    }
    return hash;
}

static s32 pc_try_emit_seamless_grid(
    SpriteLayerRec *pLayer,
    f32 orig_base_x, f32 orig_base_y,
    u32 state_mode, u8 *tail_ptr, u16 *out_bytes_ptr, s32 is_xlu)
{
    s32 cols = pLayer->w;
    s32 rows = pLayer->h;
    s32 ntiles = cols * rows;
    u16 *tiles = F5_PTR(u16, pLayer->tiles);
    u32 tex_offs[PC_SEAMLESS_MAX_TILES];
    u32 pal_offs[PC_SEAMLESS_MAX_TILES];
    u32 fmt = 0;
    u32 aux_fmt = 0;
    s32 tw = 0, th = 0;
    s32 i;
    s32 flip_x, flip_y;
    s32 is_rgba32;
    s32 max_cw, max_ch;
    s32 total_w, total_h;
    s32 stride_px;
    s32 aux_stride_px = 0;
    u32 tile_bytes;
    u32 aux_bytes = 0;
    u32 hash = 2166136261U;
    u32 needed_bytes = 0;
    s32 cache_idx = -1;
    s32 gx0, gy0;
    s16 clip_w, clip_h;
    u16 first_tile_id;
    f32 sx = pLayer->scale_x;
    f32 sy = pLayer->scale_y;
    s32 dsdx, dtdy;

    if ((pLayer->flags & (F5_LAYER_FLAG_TILE_PAL | F5_LAYER_FLAG_PRIM_COLOR | F5_LAYER_FLAG_ALPHA_MOD | F5_LAYER_FLAG_SUBTILE)) != 0) {
        return 0;
    }
    if (cols < 1 || rows < 1 || ntiles <= 1 || ntiles > PC_SEAMLESS_MAX_TILES) {
        return 0;
    }
    if (sx <= 1e-4f || sy <= 1e-4f) {
        return 0;
    }

    for (i = 0; i < ntiles; i++) {
        u16 tid = tiles[i];
        u16 tid_idx = tid & MASK_14BIT;
        u16 mat_id;
        InstRec *rec;
        u32 rfmt;
        u32 raux = 0;
        if (tid == INVALID_IDX_U16 || tid_idx >= coldtbl_ptr.texmat_count) {
            return 0;
        }
        if (!(((TexMatEntryThreadEntryLoop6 *)texmat_table)[tid_idx].flags & 1)) {
            return 0;
        }
        mat_id = ((TexMatEntryThreadEntryLoop6 *)texmat_table)[tid_idx].mat_id;
        rec = &((InstRec *)inst_rec_tbl)[mat_id];
        rfmt = rec->flags & 7U;
        if (rfmt != F5_TEX_FMT_RGBA16 && rfmt != F5_TEX_FMT_RGBA32 &&
            rfmt != F5_TEX_FMT_CI4 && rfmt != F5_TEX_FMT_CI8) {
            return 0;
        }
        if ((rec->flags & (F5_TEX_FLAG_TINT | F5_TEX_FLAG_ENV_MAP | F5_TEX_FLAG_ALPHA_BLEND | F5_TEX_FLAG_NO_MIP1)) != 0) {
            return 0;
        }
        if (rec->flags & F5_TEX_FLAG_MIP_FMT4) {
            raux = F5_TEX_FMT_I4;
        } else if (rec->flags & F5_TEX_FLAG_MIP_FMT5) {
            raux = F5_TEX_FMT_I8;
        }
        if (raux != 0 && (rfmt != F5_TEX_FMT_RGBA16 || rec->levels != 0)) {
            return 0;
        }
        if (rec->w == 0 || rec->h == 0 || rec->tex_off == 0) {
            return 0;
        }
        if (i == 0) {
            fmt = rfmt;
            aux_fmt = raux;
            tw = (s32)rec->w;
            th = (s32)rec->h;
        } else if (rfmt != fmt || raux != aux_fmt || (s32)rec->w != tw || (s32)rec->h != th) {
            return 0;
        }
        tex_offs[i] = rec->tex_off;
        if (rfmt == F5_TEX_FMT_CI4 || rfmt == F5_TEX_FMT_CI8) {
            u32 pal_va;
            if (palette_table == 0) return 0;
            pal_va = ((const u32 *)F5_PTR(const u32, palette_table))[rec->pal_id];
            if (pal_va == 0) return 0;
            pal_offs[i] = pal_va;
        } else {
            pal_offs[i] = 0;
        }
    }

    flip_x = (pLayer->flags & F5_LAYER_FLAG_FLIP_X) ? 1 : 0;
    flip_y = (pLayer->flags & F5_LAYER_FLAG_FLIP_Y) ? 1 : 0;
    is_rgba32 = (fmt == F5_TEX_FMT_RGBA32) ? 1 : 0;
    total_w = cols * tw;
    total_h = rows * th;
    if (aux_fmt != 0) {
        max_cw = PC_SEAMLESS_CHUNK_W_DUAL;
        max_ch = PC_SEAMLESS_CHUNK_H_DUAL;
    } else if (is_rgba32) {
        max_cw = PC_SEAMLESS_CHUNK_W_32;
        max_ch = PC_SEAMLESS_CHUNK_H_32;
    } else {
        max_cw = PC_SEAMLESS_CHUNK_W_16;
        max_ch = PC_SEAMLESS_CHUNK_H_16;
    }

    if (fmt == F5_TEX_FMT_CI4) {
        stride_px = (tw + 15) & ~15;
        tile_bytes = (u32)(stride_px >> 1) * (u32)th;
    } else if (fmt == F5_TEX_FMT_CI8) {
        stride_px = (tw + 7) & ~7;
        tile_bytes = (u32)stride_px * (u32)th;
    } else if (fmt == F5_TEX_FMT_RGBA16) {
        stride_px = (tw + 3) & ~3;
        tile_bytes = (u32)stride_px * (u32)th * 2U;
    } else {
        stride_px = (tw + 3) & ~3;
        tile_bytes = (u32)stride_px * (u32)th * 4U;
    }
    if (aux_fmt == F5_TEX_FMT_I4) {
        aux_stride_px = (tw + 15) & ~15;
        aux_bytes = (u32)(aux_stride_px >> 1) * (u32)th;
    } else if (aux_fmt == F5_TEX_FMT_I8) {
        aux_stride_px = (tw + 7) & ~7;
        aux_bytes = (u32)aux_stride_px * (u32)th;
    }

    /* Compute total 16-byte aligned scratch pool footprint for all padded chunks. */
    for (gy0 = 0; gy0 < total_h; gy0 += max_ch) {
        s32 ch = total_h - gy0;
        s32 pad_h;
        if (ch > max_ch) ch = max_ch;
        pad_h = ch + 2;
        for (gx0 = 0; gx0 < total_w; gx0 += max_cw) {
            s32 cw = total_w - gx0;
            s32 pad_w;
            u32 sub_b;
            if (cw > max_cw) cw = max_cw;
            pad_w = ((cw + 2) + 3) & ~3;
            sub_b = (u32)pad_w * (u32)pad_h * (is_rgba32 ? 4U : 2U);
            sub_b = (sub_b + 15U) & ~15U;
            needed_bytes += sub_b;
            if (aux_fmt != 0) {
                s32 pad_w1 = ((cw + 2) + 7) & ~7;
                u32 aux_b = ((u32)pad_w1 * (u32)pad_h + 15U) & ~15U;
                needed_bytes += aux_b;
            }
        }
    }
    if (needed_bytes == 0 || needed_bytes > PC_SEAMLESS_POOL_SIZE) {
        return 0;
    }

    /* Content hash across first, middle, and last tiles (+ palettes and aux alpha masks). */
    hash = pc_seamless_hash_u32_samples(hash, tex_offs[0], tile_bytes);
    hash = pc_seamless_hash_u32_samples(hash, tex_offs[ntiles >> 1], tile_bytes);
    hash = pc_seamless_hash_u32_samples(hash, tex_offs[ntiles - 1], tile_bytes);
    if (aux_fmt != 0) {
        hash = pc_seamless_hash_u32_samples(hash, tex_offs[0] + tile_bytes, aux_bytes);
        hash = pc_seamless_hash_u32_samples(hash, tex_offs[ntiles >> 1] + tile_bytes, aux_bytes);
        hash = pc_seamless_hash_u32_samples(hash, tex_offs[ntiles - 1] + tile_bytes, aux_bytes);
    }
    if (fmt == F5_TEX_FMT_CI4 || fmt == F5_TEX_FMT_CI8) {
        u32 pal_bytes = (fmt == F5_TEX_FMT_CI4) ? 32U : 512U;
        hash = (hash ^ pal_offs[0]) * 16777619U;
        hash = (hash ^ pal_offs[ntiles - 1]) * 16777619U;
        hash = pc_seamless_hash_u32_samples(hash, pal_offs[0], pal_bytes);
        hash = pc_seamless_hash_u32_samples(hash, pal_offs[ntiles - 1], pal_bytes);
    }

    for (i = 0; i < PC_SEAMLESS_MAX_CACHE; i++) {
        PcSeamlessCacheEntry *e = &g_pc_seamless_cache[i];
        if (e->valid &&
            e->cols == cols && e->rows == rows &&
            e->tw == (u16)tw && e->th == (u16)th &&
            e->fmt == (u8)fmt && e->aux_fmt == (u8)aux_fmt &&
            e->flip_x == (u8)flip_x && e->flip_y == (u8)flip_y &&
            e->first_tex == tex_offs[0] && e->last_tex == tex_offs[ntiles - 1] &&
            e->hash == hash && e->pool_bytes == needed_bytes) {
            cache_idx = i;
            e->last_use = ++g_pc_seamless_use_seq;
            break;
        }
    }

    if (cache_idx < 0) {
        u32 alloc_off;
        u32 cur_off;
        s32 lru_idx = 0;
        u32 lru_use = 0xFFFFFFFFU;
        if (g_pc_seamless_bump_off + needed_bytes > PC_SEAMLESS_POOL_SIZE) {
            g_pc_seamless_bump_off = 0;
        }
        alloc_off = g_pc_seamless_bump_off;
        g_pc_seamless_bump_off += needed_bytes;

        /* Evict any cached entry overlapping [alloc_off, alloc_off + needed_bytes) and find a free/LRU slot. */
        for (i = 0; i < PC_SEAMLESS_MAX_CACHE; i++) {
            PcSeamlessCacheEntry *e = &g_pc_seamless_cache[i];
            if (e->valid) {
                if (e->pool_off < alloc_off + needed_bytes &&
                    alloc_off < e->pool_off + e->pool_bytes) {
                    e->valid = 0;
                }
            }
            if (!e->valid && cache_idx < 0) {
                cache_idx = i;
            } else if (e->valid && e->last_use < lru_use) {
                lru_use = e->last_use;
                lru_idx = i;
            }
        }
        if (cache_idx < 0) {
            cache_idx = lru_idx;
        }

        cur_off = alloc_off;
        for (gy0 = 0; gy0 < total_h; gy0 += max_ch) {
            s32 ch = total_h - gy0;
            s32 pad_h;
            if (ch > max_ch) ch = max_ch;
            pad_h = ch + 2;
            for (gx0 = 0; gx0 < total_w; gx0 += max_cw) {
                s32 cw = total_w - gx0;
                s32 pad_w, ty, tx;
                u32 sub_b;
                if (cw > max_cw) cw = max_cw;
                pad_w = ((cw + 2) + 3) & ~3;
                sub_b = (u32)pad_w * (u32)pad_h * (is_rgba32 ? 4U : 2U);
                sub_b = (sub_b + 15U) & ~15U;
                if (is_rgba32) {
                    u32 *dst32 = F5_PTR(u32, PC_SEAMLESS_POOL_VA_BASE + cur_off);
                    for (ty = 0; ty < pad_h; ty++) {
                        s32 gy_scr = gy0 + ty - 1;
                        s32 gy, dst_swiz;
                        if (gy_scr < 0) gy_scr = 0;
                        if (gy_scr >= total_h) gy_scr = total_h - 1;
                        gy = flip_y ? (total_h - 1 - gy_scr) : gy_scr;
                        dst_swiz = (ty & 1) ? 2 : 0;
                        for (tx = 0; tx < pad_w; tx++) {
                            s32 gx_scr = gx0 + tx - 1;
                            s32 gx;
                            if (gx_scr < 0) gx_scr = 0;
                            if (gx_scr >= total_w) gx_scr = total_w - 1;
                            gx = flip_x ? (total_w - 1 - gx_scr) : gx_scr;
                            dst32[ty * pad_w + (tx ^ dst_swiz)] =
                                pc_seamless_sample_32(tex_offs, cols, tw, th, stride_px, gx, gy);
                        }
                    }
                } else {
                    u16 *dst16 = F5_PTR(u16, PC_SEAMLESS_POOL_VA_BASE + cur_off);
                    for (ty = 0; ty < pad_h; ty++) {
                        s32 gy_scr = gy0 + ty - 1;
                        s32 gy, dst_swiz;
                        if (gy_scr < 0) gy_scr = 0;
                        if (gy_scr >= total_h) gy_scr = total_h - 1;
                        gy = flip_y ? (total_h - 1 - gy_scr) : gy_scr;
                        dst_swiz = (ty & 1) ? 2 : 0;
                        for (tx = 0; tx < pad_w; tx++) {
                            s32 gx_scr = gx0 + tx - 1;
                            s32 gx;
                            if (gx_scr < 0) gx_scr = 0;
                            if (gx_scr >= total_w) gx_scr = total_w - 1;
                            gx = flip_x ? (total_w - 1 - gx_scr) : gx_scr;
                            dst16[ty * pad_w + (tx ^ dst_swiz)] =
                                pc_seamless_sample_16(fmt, tex_offs, pal_offs, cols, tw, th, stride_px, gx, gy);
                        }
                    }
                }
                cur_off += sub_b;

                if (aux_fmt != 0) {
                    s32 pad_w1 = ((cw + 2) + 7) & ~7;
                    u32 aux_b = ((u32)pad_w1 * (u32)pad_h + 15U) & ~15U;
                    u8 *dst8 = F5_PTR(u8, PC_SEAMLESS_POOL_VA_BASE + cur_off);
                    for (ty = 0; ty < pad_h; ty++) {
                        s32 gy_scr = gy0 + ty - 1;
                        s32 gy, dst_swiz;
                        if (gy_scr < 0) gy_scr = 0;
                        if (gy_scr >= total_h) gy_scr = total_h - 1;
                        gy = flip_y ? (total_h - 1 - gy_scr) : gy_scr;
                        dst_swiz = (ty & 1) ? 4 : 0;
                        for (tx = 0; tx < pad_w1; tx++) {
                            s32 gx_scr = gx0 + tx - 1;
                            s32 gx;
                            if (gx_scr < 0) gx_scr = 0;
                            if (gx_scr >= total_w) gx_scr = total_w - 1;
                            gx = flip_x ? (total_w - 1 - gx_scr) : gx_scr;
                            dst8[ty * pad_w1 + (tx ^ dst_swiz)] =
                                pc_seamless_sample_aux_i8(aux_fmt, tex_offs, tile_bytes, cols, tw, th, aux_stride_px, gx, gy);
                        }
                    }
                    cur_off += aux_b;
                }
            }
        }

        {
            PcSeamlessCacheEntry *e = &g_pc_seamless_cache[cache_idx];
            e->valid = 1;
            e->fmt = (u8)fmt;
            e->aux_fmt = (u8)aux_fmt;
            e->flip_x = (u8)flip_x;
            e->flip_y = (u8)flip_y;
            e->is_rgba32 = (u8)is_rgba32;
            e->cols = (s16)cols;
            e->rows = (s16)rows;
            e->tw = (u16)tw;
            e->th = (u16)th;
            e->first_tex = tex_offs[0];
            e->last_tex = tex_offs[ntiles - 1];
            e->hash = hash;
            e->pool_off = alloc_off;
            e->pool_bytes = needed_bytes;
            e->last_use = ++g_pc_seamless_use_seq;
        }
    }

    first_tile_id = tiles[0] & MASK_14BIT;
    if (is_xlu) {
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, material_stamp_pair_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), first_tile_id, state_mode, 2, tail_ptr, 0, &dl_capacity_watermark, 0));
    } else {
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, bucket_dl_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), first_tile_id, state_mode, 2, tail_ptr, (u8 *)out_bytes_ptr, 0, &dl_capacity_watermark, 0));
    }

    /* Flush tile 0's pending material sub-DL (combiner/othermode setup) via a
     * zero-area G_TEXRECT so our first padded chunk's TMEM load is never clobbered
     * by pendingCall, then disable TLUT mode if CI4/CI8 was expanded to RGBA16. */
    {
        Gfx *g;
        pc_dl_ensure_space(3);
        g = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        g[0].words.dl_cmd_word = G_TEXRECT;
        g[0].words.dl_arg_word = 0;
        g[1].words.dl_cmd_word = 0;
        g[1].words.dl_arg_word = 0;
        F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 2);
        if (fmt == F5_TEX_FMT_CI4 || fmt == F5_TEX_FMT_CI8) {
            g = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            g->words.dl_cmd_word = F5_G_OTHERMODE_TEXFILT;
            g->words.dl_arg_word = 0; /* G_TT_NONE */
        }
    }

    clip_w = (s16)(coldtbl_ptr.w << 2);
    clip_h = (s16)(coldtbl_ptr.h << 2);
    dsdx = pc_round_f32(1024.0f / sx);
    dtdy = pc_round_f32(1024.0f / sy);
    if (dsdx < 1) dsdx = 1;
    if (dsdx > 32767) dsdx = 32767;
    if (dtdy < 1) dtdy = 1;
    if (dtdy > 32767) dtdy = 32767;

    {
        u32 cur_off = g_pc_seamless_cache[cache_idx].pool_off;
        u32 settile_base = is_rgba32 ? 0xF5180000U : 0xF5100000U;
        u32 settimg_cmd  = is_rgba32 ? 0xFD180000U : 0xFD100000U;
        for (gy0 = 0; gy0 < total_h; gy0 += max_ch) {
            s32 ch = total_h - gy0;
            s32 pad_h;
            f32 qy0, qy1;
            if (ch > max_ch) ch = max_ch;
            pad_h = ch + 2;
            qy0 = orig_base_y + ((f32)(gy0 << 2)) * sy;
            qy1 = orig_base_y + ((f32)((gy0 + ch) << 2)) * sy;
            for (gx0 = 0; gx0 < total_w; gx0 += max_cw) {
                s32 cw = total_w - gx0;
                s32 pad_w, pad_w1 = 0;
                u32 sub_b, sub_phys, aux_phys = 0, lb_cnt, line_w;
                f32 qx0, qx1;
                s16 x0, y0, x1, y1;
                s32 texU0, texV0;
                u32 tsize_w1;
                Gfx *g;
                if (cw > max_cw) cw = max_cw;
                pad_w = ((cw + 2) + 3) & ~3;
                sub_b = (u32)pad_w * (u32)pad_h * (is_rgba32 ? 4U : 2U);
                sub_b = (sub_b + 15U) & ~15U;
                sub_phys = PC_SEAMLESS_POOL_PHYS_BASE + cur_off;
                cur_off += sub_b;
                if (aux_fmt != 0) {
                    u32 aux_b;
                    pad_w1 = ((cw + 2) + 7) & ~7;
                    aux_b = ((u32)pad_w1 * (u32)pad_h + 15U) & ~15U;
                    aux_phys = PC_SEAMLESS_POOL_PHYS_BASE + cur_off;
                    cur_off += aux_b;
                }

                qx0 = orig_base_x + ((f32)(gx0 << 2)) * sx;
                qx1 = orig_base_x + ((f32)((gx0 + cw) << 2)) * sx;
                x0 = (s16)pc_round_f32(qx0);
                y0 = (s16)pc_round_f32(qy0);
                x1 = (s16)pc_round_f32(qx1);
                y1 = (s16)pc_round_f32(qy1);
                if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= clip_w || y0 >= clip_h) {
                    continue;
                }
                if (x0 < 0) x0 = 0;
                if (y0 < 0) y0 = 0;
                if (x1 > clip_w) x1 = clip_w;
                if (y1 > clip_h) y1 = clip_h;
                if (x1 <= x0 || y1 <= y0) {
                    continue;
                }

                texU0 = pc_round_f32((1.0f + (((f32)x0 - qx0) * 0.25f) / sx) * 32.0f);
                texV0 = pc_round_f32((1.0f + (((f32)y0 - qy0) * 0.25f) / sy) * 32.0f);
                if (texU0 < 0) texU0 = 0;
                if (texV0 < 0) texV0 = 0;

                lb_cnt = (u32)(pad_w * pad_h - 1);
                line_w = (u32)(pad_w >> 2);
                tsize_w1 = ((((u32)(cw + 1) << 2) & F5_G_COORD_12BIT_MASK) << 12) | (((u32)(ch + 1) << 2) & F5_G_COORD_12BIT_MASK);

                pc_dl_ensure_space(aux_fmt != 0 ? 18 : 10);
                g = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                g[0].words.dl_cmd_word = 0xE7000000U; /* G_RDPPIPESYNC */
                g[0].words.dl_arg_word = 0;
                g[1].words.dl_cmd_word = settile_base; /* G_SETTILE tile 7 at tmem=0 */
                g[1].words.dl_arg_word = 0x07000000U;
                g[2].words.dl_cmd_word = settimg_cmd;  /* G_SETTIMG w=1 */
                g[2].words.dl_arg_word = sub_phys;
                g[3].words.dl_cmd_word = 0xE6000000U; /* G_RDPLOADSYNC */
                g[3].words.dl_arg_word = 0;
                g[4].words.dl_cmd_word = 0xF3000000U; /* G_LOADBLOCK tile 7, dxt=0 */
                g[4].words.dl_arg_word = 0x07000000U | ((lb_cnt & F5_G_COORD_12BIT_MASK) << 12);
                g[5].words.dl_cmd_word = 0xE7000000U; /* G_RDPPIPESYNC */
                g[5].words.dl_arg_word = 0;
                g[6].words.dl_cmd_word = settile_base | ((line_w & 0x1FFU) << 9); /* G_SETTILE tile 0 at tmem=0 */
                g[6].words.dl_arg_word = 0x00080200U; /* cmt=CLAMP, cms=CLAMP */
                g[7].words.dl_cmd_word = 0xF2000000U; /* G_SETTILESIZE tile 0 */
                g[7].words.dl_arg_word = tsize_w1;
                if (aux_fmt != 0) {
                    u32 lb_cnt1 = (u32)(((pad_w1 * pad_h) >> 1) - 1);
                    u32 line_w1 = (u32)(pad_w1 >> 3);
                    g[8].words.dl_cmd_word = 0xE7000000U; /* G_RDPPIPESYNC */
                    g[8].words.dl_arg_word = 0;
                    g[9].words.dl_cmd_word = 0xF5900100U; /* G_SETTILE tile 7 I16 at tmem=0x100 */
                    g[9].words.dl_arg_word = 0x07000000U;
                    g[10].words.dl_cmd_word = 0xFD900000U; /* G_SETTIMG I16 */
                    g[10].words.dl_arg_word = aux_phys;
                    g[11].words.dl_cmd_word = 0xE6000000U; /* G_RDPLOADSYNC */
                    g[11].words.dl_arg_word = 0;
                    g[12].words.dl_cmd_word = 0xF3000000U; /* G_LOADBLOCK tile 7, dxt=0 */
                    g[12].words.dl_arg_word = 0x07000000U | ((lb_cnt1 & F5_G_COORD_12BIT_MASK) << 12);
                    g[13].words.dl_cmd_word = 0xE7000000U; /* G_RDPPIPESYNC */
                    g[13].words.dl_arg_word = 0;
                    g[14].words.dl_cmd_word = 0xF5880100U | ((line_w1 & 0x1FFU) << 9); /* G_SETTILE tile 1 I8 at tmem=0x100 */
                    g[14].words.dl_arg_word = 0x01080200U; /* tile=1, cmt=CLAMP, cms=CLAMP */
                    g[15].words.dl_cmd_word = 0xF2000000U; /* G_SETTILESIZE tile 1 */
                    g[15].words.dl_arg_word = 0x01000000U | tsize_w1;
                    pc_gfx_tag_texrect_mode((u32)&g[16] & F5_SEG_ADDR_MASK, g_pc_quad_texrect_mode);
                    g[16].words.dl_cmd_word = ((u32)(x1 & F5_G_COORD_12BIT_MASK) << 12) | ((u32)(y1 & F5_G_COORD_12BIT_MASK)) | G_TEXRECT;
                    g[16].words.dl_arg_word = ((u32)(x0 & F5_G_COORD_12BIT_MASK) << 12) | ((u32)(y0 & F5_G_COORD_12BIT_MASK));
                    g[17].words.dl_cmd_word = ((u32)(texU0 & 0xFFFF) << 16) | ((u32)(texV0 & 0xFFFF));
                    g[17].words.dl_arg_word = ((u32)(dsdx & 0xFFFF) << 16) | ((u32)(dtdy & 0xFFFF));
                    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 18);
                } else {
                    pc_gfx_tag_texrect_mode((u32)&g[8] & F5_SEG_ADDR_MASK, g_pc_quad_texrect_mode);
                    g[8].words.dl_cmd_word = ((u32)(x1 & F5_G_COORD_12BIT_MASK) << 12) | ((u32)(y1 & F5_G_COORD_12BIT_MASK)) | G_TEXRECT;
                    g[8].words.dl_arg_word = ((u32)(x0 & F5_G_COORD_12BIT_MASK) << 12) | ((u32)(y0 & F5_G_COORD_12BIT_MASK));
                    g[9].words.dl_cmd_word = ((u32)(texU0 & 0xFFFF) << 16) | ((u32)(texV0 & 0xFFFF));
                    g[9].words.dl_arg_word = ((u32)(dsdx & 0xFFFF) << 16) | ((u32)(dtdy & 0xFFFF));
                    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 10);
                }
            }
        }
    }
    return 1;
}

void sprite_layer_tile_dl_emit(SpriteLayerRec *pLayer, SpriteListRec *pSpriteCtx)
{
    u16 out_bytes;
    u32 prev_color_slot;
    s32 tile_id;
    u32 max_mat;
    u32 state_mode;
    CoordPair *coords_ptr;
    u8 *tail_ptr;
    u32 next_mat;
    f32 w;
    f32 base_x;
    f32 base_y;
    f32 h;
    f32 qx;
    f32 qy;
    u32 min_mat;
    StampNodeThreadEntryLoop6 *node;
    StampNodeThreadEntryLoop6 *cursor;
    f32 row;
    f32 col;
    u32 slot_idx;
    u32 mat;
    s32 idx;
    Gfx *dl_start;
    F5ColorRGBA *col_ptr;
    u32 mat_id;
    coords_ptr = (void *) 0;
    h = 0.0f;
    w = 0.0f;
    g_pc_quad_texrect_mode = (s32)((pLayer->flags >> 30) & 3U);
    if (pLayer->flags & F5_LAYER_FLAG_SORT_MAT)
    {
        pLayer->shadow_col.a = (pLayer->colors[0].a * pLayer->alpha) >> 8;
    }
    idx = 0;
    cursor = (StampNodeThreadEntryLoop6 *) stamp_tag_sweep();
    min_mat = INVALID_IDX_U16_U;
    max_mat = 0;
    prev_color_slot = INVALID_HANDLE_U32;
    tail_ptr = &((u8 *) (&out_bytes))[1];
    for (row = 0.0f; row < ((f32) pLayer->h); row += 1.0f)
    {
        for (col = 0.0f; col < ((f32) pLayer->w); col += 1.0f)
        {
            tile_id = F5_PTR(u16, pLayer->tiles)[idx] & MASK_14BIT;
            if (tile_id != MASK_14BIT)
            {
                if (((TexMatEntryThreadEntryLoop6 *)texmat_table)[tile_id].flags & 1)
                {
                    mat = ((TexMatEntryThreadEntryLoop6 *)texmat_table)[tile_id].mat_id + 1;
                }
                else
                {
                    mat = 0;
                }
                if (mat < min_mat)
                {
                    min_mat = mat;
                }
                if (max_mat < mat)
                {
                    max_mat = mat;
                }
                node = cursor++;
                node->u.pos.x = (u32) col;
                node->u.pos.y = (u32) row;
                if (F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] == g_dl_stamp_gen_tag)
                {
                    node->next = (u32)F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampNodeThreadEntryLoop6);
                }
                else
                {
                    node->next = 0;
                    F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] = g_dl_stamp_gen_tag;
                }
                F5_PTR_IDX_STORE(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampNodeThreadEntryLoop6, node);
            }
            idx++;
        }

    }

    {
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        s32 _lane;
        DisplayListChunk *_chunk;
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        _chunk = dl_chunk_pop();
        if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
        {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
            _chunk->prev = (F5Ptr32)0;
        }
        else
        {
            DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
            _tail->next = (F5Ptr32)(u32)_chunk;
            _chunk->prev = (F5Ptr32)(u32)_tail;
        }
        _chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
    }
    ;
    dl_start = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    state_mode = F5_RM_LAYER_BASE;
    if (!(pLayer->flags & 4))
    {
        state_mode |= F5_RM_LAYER_FILTER;
    }
    if (!(pLayer->flags & 8))
    {
        state_mode |= F5_RM_LAYER_BLEND;
    }
    if (pLayer->flags & F5_LAYER_FLAG_POINT_SAMP)
    {
        state_mode |= F5_RM_FLAG_NO_TLUT;
    }
    state_mode |= pLayer->flags & F5_RM_FLAG_BLEND_A_MASK;
    state_mode |= pLayer->flags & F5_RM_FLAG_BLEND_B_MASK;
    if (pLayer->flags & F5_LAYER_FLAG_CULL_MODE)
    {
        f32 depth = pLayer->depth;
        u32 *cfg_p = ((u32 *)(&g_dl_prim_depth_word));
        f32 scale;
        if (depth < g_dl_cam_near_z)
        {
            scale = g_dl_cam_near_z * 256.0f;
        }
        else
        {
            scale = depth * 256.0f;
        }
        scale = ((g_dl_persp_z_coef * scale) + g_dl_persp_z_bias) / scale;
        {
            f32 c = -1.0f;
            if (!(scale < (-1.0f)))
            {
                if (scale > 1.0f)
                {
                    c = 1.0f;
                }
                else
                {
                    c = scale;
                }
            }
            *cfg_p = ((u32) (((c * 511.0f) + 511.0f) * 32.0f)) & F5_U16_MASK_U;
        }
        state_mode |= F5_RM_FLAG_ZBUF_UPD;
    }
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), state_mode, (u8 *) (&out_bytes), tail_ptr));
    if (!(pLayer->flags & F5_LAYER_FLAG_PRIM_COLOR))
    {
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            s32 _lane;
            DisplayListChunk *_chunk;
            _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            _cur->words.dl_arg_word = 0;
            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            _chunk = dl_chunk_pop();
            if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
            {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
            }
            else
            {
                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
            }
            _chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
        }
        ;
        if (pLayer->flags & 2)
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
            p->words.dl_arg_word = (((((u32) pLayer->colors[0].r) << 24) | (((u32) pLayer->colors[0].g) << 16)) | (((u32) pLayer->colors[0].b) << 8)) | ((u32) pLayer->colors[0].a);
        }
        else
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
            p->words.dl_arg_word = F5_RGBA_WHITE;
        }
    }
    base_x = (pLayer->pos_x + ((f32) pSpriteCtx->origin_x)) * 4.0f;
    base_y = (pLayer->pos_y + ((f32) pSpriteCtx->origin_y)) * 4.0f;
    if (pLayer->flags & F5_LAYER_FLAG_TILE_PAL)
    {
        coords_ptr = F5_PTR(CoordPair, pLayer->coords);
    }
    else
    {
        idx = 0;
        while (F5_PTR(u16, pLayer->tiles)[idx] == INVALID_IDX_U16)
        {
            idx++;
        }

        mat_id = ((TexMatEntryThreadEntryLoop6 *)texmat_table)[F5_PTR(u16, pLayer->tiles)[idx]].mat_id;
        w = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].w << 2)) * pLayer->scale_x;
        h = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].h << 2)) * pLayer->scale_y;
        if (pLayer->flags & F5_LAYER_FLAG_FLIP_X)
        {
            base_x += w * ((f32) (pLayer->w - 1));
        }
        if (pLayer->flags & F5_LAYER_FLAG_FLIP_Y)
        {
            base_y += h * ((f32) (pLayer->h - 1));
        }
    }
    if (!(pLayer->flags & 1))
    {
        if (pLayer->flags & F5_LAYER_FLAG_CTR_PIVOT)
        {
            Gfx *p;
            if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
                Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                s32 _lane;
                DisplayListChunk *_chunk;
                _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                _cur->words.dl_arg_word = 0;
                _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                _chunk = dl_chunk_pop();
                if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                {
                    F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                }
                else
                {
                    DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                }
                _chunk->next = (F5Ptr32)0;
                F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
            }
            ;
            p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SEG_STATE;
            p->words.dl_arg_word = 1;
        }
        dl_renderer_table[(s16) (g_dl_renderer_table_cursor++)] = (u32)dl_start;
        if (!pc_try_emit_seamless_grid(pLayer, (pLayer->pos_x + ((f32) pSpriteCtx->origin_x)) * 4.0f, (pLayer->pos_y + ((f32) pSpriteCtx->origin_y)) * 4.0f, state_mode, tail_ptr, &out_bytes, 0))
        for (mat = min_mat; mat <= max_mat; mat++)
        {
            next_mat = mat + 1;
            if (F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] == g_dl_stamp_gen_tag)
            {
                node = F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampNodeThreadEntryLoop6);
                idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
                tile_id = F5_PTR(u16, pLayer->tiles)[idx] & MASK_14BIT;
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, bucket_dl_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u16) tile_id, state_mode, 2, tail_ptr, (u8 *) (&out_bytes), 0, &dl_capacity_watermark, 0));
                while (node != NULL)
                {
                    f32 qx_end;
                    f32 qy_end;
                    if (pLayer->flags & F5_LAYER_FLAG_TILE_PAL)
                    {
                        mat_id = ((TexMatEntryThreadEntryLoop6 *)texmat_table)[tile_id].mat_id;
                        idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
                        w = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].w << 2)) * pLayer->scale_x;
                        qx = base_x + ((((f32) coords_ptr[idx].x) * pLayer->scale_x) * 4.0f);
                        qy = base_y + ((((f32) coords_ptr[idx].y) * pLayer->scale_y) * 4.0f);
                        h = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].h << 2)) * pLayer->scale_y;
                        qx_end = qx + w;
                        qy_end = qy + h;
                        if (pLayer->flags & F5_LAYER_FLAG_PRIM_COLOR)
                        {
                            slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
                            if (slot_idx != prev_color_slot)
                            {
                                col_ptr = &pLayer->colors[slot_idx];
                                if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                                {
                                    Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                                    F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                                    s32 _lane;
                                    DisplayListChunk *_chunk;
                                    _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                                    _cur->words.dl_arg_word = 0;
                                    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                                    _chunk = dl_chunk_pop();
                                    if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                                    {
                                        F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                                        _chunk->prev = (F5Ptr32)0;
                                    }
                                    else
                                    {
                                        DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                                        _tail->next = (F5Ptr32)(u32)_chunk;
                                        _chunk->prev = (F5Ptr32)(u32)_tail;
                                    }
                                    _chunk->next = (F5Ptr32)0;
                                    F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                                    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                                    F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                                }
                                ;
                                {
                                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                    p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                                    p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) pLayer->colors[0].a);
                                }
                                prev_color_slot = slot_idx;
                            }
                        }
                    }
                    else
                    {
                        f32 nx = (f32) node->u.pos.x;
                        if (pLayer->flags & F5_LAYER_FLAG_FLIP_X)
                        {
                            qx = base_x + ((-w) * nx);
                            qx_end = base_x + ((-w) * (f32)(node->u.pos.x - 1));
                        }
                        else
                        {
                            qx = base_x + (w * nx);
                            qx_end = base_x + (w * (f32)(node->u.pos.x + 1));
                        }
                        {
                            f32 ny = (f32) node->u.pos.y;
                            if (pLayer->flags & F5_LAYER_FLAG_FLIP_Y)
                            {
                                qy = base_y + ((-h) * ny);
                                qy_end = base_y + ((-h) * (f32)(node->u.pos.y - 1));
                            }
                            else
                            {
                                qy = base_y + (h * ny);
                                qy_end = base_y + (h * (f32)(node->u.pos.y + 1));
                            }
                        }
                    }
                    dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), pLayer->scale_x, pLayer->scale_y, pLayer->flags);
                    node = F5_PTR(StampNodeThreadEntryLoop6, node->next);
                }

            }
        }

        if (pLayer->flags & F5_LAYER_FLAG_CTR_PIVOT)
        {
            Gfx *p;
            if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
                Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                s32 _lane;
                DisplayListChunk *_chunk;
                _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                _cur->words.dl_arg_word = 0;
                _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                _chunk = dl_chunk_pop();
                if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                {
                    F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                }
                else
                {
                    DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                }
                _chunk->next = (F5Ptr32)0;
                F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
            }
            ;
            p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MW_SEG_STATE;
            p->words.dl_arg_word = 0;
        }
    }
    else
    {
        if (pLayer->flags & F5_LAYER_FLAG_SCISSOR)
        {
            dl_renderer_table[(s16) (g_dl_renderer_table_cursor++)] = (u32)dl_start;
        }
        else
        {
            idx = 0;
            if (pLayer->flags & F5_LAYER_FLAG_CULL_MODE)
            {
                idx = (s32) ((pLayer->depth * 256.0f) * 0.0009765625f);
                idx = (idx < 0) ? (0) : ((idx >= 32) ? (31) : (idx));
            }
            {
                if (stamp_index < 64) {
                    DrawNode *base = g_dl_xlu_sprite_draw_nodes;
                    DrawNode *dn = &base[stamp_index];
                    DrawNode *prev = F5_PTR(DrawNode, g_dl_seg_buckets[dl_segment_count].xlu[idx]);
                    g_dl_seg_buckets[dl_segment_count].xlu[idx] = (u32)dn;
                    g_dl_xlu_sprite_draw_nodes[stamp_index++].dl = (u32)dl_start;
                    dn->next = (u32)prev;
                }
            }
        }
        if (!pc_try_emit_seamless_grid(pLayer, (pLayer->pos_x + ((f32) pSpriteCtx->origin_x)) * 4.0f, (pLayer->pos_y + ((f32) pSpriteCtx->origin_y)) * 4.0f, state_mode, tail_ptr, &out_bytes, 1))
        for (mat = min_mat; mat <= max_mat; mat++)
        {
            next_mat = mat + 1;
            if (F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] == g_dl_stamp_gen_tag)
            {
                node = F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampNodeThreadEntryLoop6);
                idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
                tile_id = F5_PTR(u16, pLayer->tiles)[idx] & MASK_14BIT;
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, material_stamp_pair_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u16) tile_id, state_mode, 2, tail_ptr, 0, &dl_capacity_watermark, 0));
                while (node != NULL)
                {
                    f32 qx_end;
                    f32 qy_end;
                    if (pLayer->flags & F5_LAYER_FLAG_TILE_PAL)
                    {
                        f32 tx;
                        f32 ty;
                        mat_id = ((TexMatEntryThreadEntryLoop6 *)texmat_table)[tile_id].mat_id;
                        idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
                        w = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].w << 2)) * pLayer->scale_x;
                        tx = ((f32) coords_ptr[idx].x) * pLayer->scale_x;
                        ty = ((f32) coords_ptr[idx].y) * pLayer->scale_y;
                        h = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].h << 2)) * pLayer->scale_y;
                        tx *= 4.0f;
                        ty *= 4.0f;
                        qx = base_x + tx;
                        qy = base_y + ty;
                        qx_end = qx + w;
                        qy_end = qy + h;
                        if (pLayer->flags & F5_LAYER_FLAG_PRIM_COLOR)
                        {
                            slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
                            if (slot_idx != prev_color_slot)
                            {
                                col_ptr = &pLayer->colors[slot_idx];
                                if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                                {
                                    Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                                    F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                                    s32 _lane;
                                    DisplayListChunk *_chunk;
                                    _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                                    _cur->words.dl_arg_word = 0;
                                    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                                    _chunk = dl_chunk_pop();
                                    if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                                    {
                                        F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                                        _chunk->prev = (F5Ptr32)0;
                                    }
                                    else
                                    {
                                        DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                                        _tail->next = (F5Ptr32)(u32)_chunk;
                                        _chunk->prev = (F5Ptr32)(u32)_tail;
                                    }
                                    _chunk->next = (F5Ptr32)0;
                                    F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                                    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                                    F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                                }
                                ;
                                {
                                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                    p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                                    p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) ((pLayer->flags & F5_LAYER_FLAG_TILE_ALPHA) ? (col_ptr->a) : (pLayer->colors[0].a)));
                                }
                                prev_color_slot = slot_idx;
                            }
                        }
                    }
                    else
                    {
                        f32 nx = (f32) node->u.pos.x;
                        if (pLayer->flags & F5_LAYER_FLAG_FLIP_X)
                        {
                            qx = base_x + ((-w) * nx);
                            qx_end = base_x + ((-w) * (f32)(node->u.pos.x - 1));
                        }
                        else
                        {
                            qx = base_x + (w * nx);
                            qx_end = base_x + (w * (f32)(node->u.pos.x + 1));
                        }
                        {
                            f32 ny = (f32) node->u.pos.y;
                            if (pLayer->flags & F5_LAYER_FLAG_FLIP_Y)
                            {
                                qy = base_y + ((-h) * ny);
                                qy_end = base_y + ((-h) * (f32)(node->u.pos.y - 1));
                            }
                            else
                            {
                                qy = base_y + (h * ny);
                                qy_end = base_y + (h * (f32)(node->u.pos.y + 1));
                            }
                        }
                    }
                    if (pLayer->flags & F5_LAYER_FLAG_ALPHA_MOD)
                    {
                        if (pLayer->flags & F5_LAYER_FLAG_TILE_PAL)
                        {
                            slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
                        }
                        else
                        {
                            slot_idx = 0;
                        }
                        col_ptr = &pLayer->colors[slot_idx];
                        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                        {
                            Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                            s32 _lane;
                            DisplayListChunk *_chunk;
                            _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                            _cur->words.dl_arg_word = 0;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                            {
                                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                        }
                        ;
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                            p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) pLayer->colors[0].a);
                        }
                        dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), pLayer->scale_x, pLayer->scale_y, pLayer->flags);
                        col_ptr = &pLayer->shadow_col;
                        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                        {
                            Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                            s32 _lane;
                            DisplayListChunk *_chunk;
                            _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                            _cur->words.dl_arg_word = 0;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                            {
                                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                        }
                        ;
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                            p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) col_ptr->a);
                        }
                        qx += (f32) pLayer->shadow_dx;
                        qy += (f32) pLayer->shadow_dy;
                        qx_end += (f32) pLayer->shadow_dx;
                        qy_end += (f32) pLayer->shadow_dy;
                        dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), pLayer->scale_x, pLayer->scale_y, pLayer->flags);
                    }
                    else
                        if (pLayer->flags & F5_LAYER_FLAG_SUBTILE)
                    {
                        s32 sh_a;
                        col_ptr = &pLayer->shadow_col;
                        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                        {
                            Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                            s32 _lane;
                            DisplayListChunk *_chunk;
                            _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                            _cur->words.dl_arg_word = 0;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                            {
                                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                        }
                        ;
                        if (pLayer->flags & F5_LAYER_FLAG_TILE_ALPHA)
                        {
                            slot_idx = (pLayer->flags & F5_LAYER_FLAG_TILE_PAL) ? (F5_PTR(u16, pLayer->tiles)[idx] >> 14) : (0);
                            sh_a = ((pLayer->colors + slot_idx)->a * pLayer->alpha) >> 8;
                        }
                        else
                        {
                            sh_a = col_ptr->a;
                        }
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                            p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) sh_a);
                        }
                        qx += (f32) pLayer->shadow_dx;
                        qy += (f32) pLayer->shadow_dy;
                        qx_end += (f32) pLayer->shadow_dx;
                        qy_end += (f32) pLayer->shadow_dy;
                        dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), pLayer->scale_x, pLayer->scale_y, pLayer->flags);
                        if (pLayer->flags & F5_LAYER_FLAG_TILE_PAL)
                        {
                            slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
                        }
                        else
                        {
                            slot_idx = 0;
                        }
                        col_ptr = &pLayer->colors[slot_idx];
                        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                        {
                            Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                            s32 _lane;
                            DisplayListChunk *_chunk;
                            _cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                            _cur->words.dl_arg_word = 0;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                            {
                                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                        }
                        ;
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                            p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) ((pLayer->flags & F5_LAYER_FLAG_TILE_ALPHA) ? (col_ptr->a) : (pLayer->colors[0].a)));
                        }
                        qx -= (f32) pLayer->shadow_dx;
                        qy -= (f32) pLayer->shadow_dy;
                        qx_end -= (f32) pLayer->shadow_dx;
                        qy_end -= (f32) pLayer->shadow_dy;
                        dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), pLayer->scale_x, pLayer->scale_y, pLayer->flags);
                    }
                    else
                    {
                        dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), pLayer->scale_x, pLayer->scale_y, pLayer->flags);
                    }
                    node = F5_PTR(StampNodeThreadEntryLoop6, node->next);
                }

            }
        }

    }
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;
    g_pc_quad_texrect_mode = 0;
}

void sprite_render_dispatch(SpriteListRec *ctx, u8 is_hi) {
    SpriteLayerRec *node;
    if (is_hi != 0) {
        node = ((SpriteLayerRec *)F5_PTR(void, ctx->list_hi));
    } else {
        node = ((SpriteLayerRec *)F5_PTR(void, ctx->list_lo));
    }
    if (node != 0) {
        if (is_hi != 0) {
            dl_seg_record_table[dl_segment_count].b_start = g_dl_renderer_table_cursor;
        } else {
            dl_seg_record_table[dl_segment_count].a_start = g_dl_renderer_table_cursor;
        }
        while (node != 0) {
            sprite_layer_tile_dl_emit(node, ctx);
            node = F5_PTR(struct SpriteLayerRec, node->next);
        }
        if (is_hi != 0) {
            dl_seg_record_table[dl_segment_count].b_end = g_dl_renderer_table_cursor;
        } else {
            dl_seg_record_table[dl_segment_count].a_end = g_dl_renderer_table_cursor;
        }
    } else {
        if (is_hi != 0) {
            dl_seg_record_table[dl_segment_count].b_end = 0;
            dl_seg_record_table[dl_segment_count].b_start = 0;
        } else {
            dl_seg_record_table[dl_segment_count].a_end = 0;
            dl_seg_record_table[dl_segment_count].a_start = 0;
        }
    }
}

void dl_quad_emit(s16 x0, s16 y0, s16 x1, s16 y1, f32 sx, f32 sy, s32 flags) {
    s16 clip_w = (s16)(coldtbl_ptr.w << 2);
    s16 clip_h = (s16)(coldtbl_ptr.h << 2);
    s32 texU0;
    s32 texV0;
    Gfx *gfx;

    if (x1 < 0 || y1 < 0) {
        return;
    }
    if (x0 >= clip_w || y0 >= clip_h) {
        return;
    }

    if (x0 < 0) {
        s32 res;
        if (flags & F5_LAYER_FLAG_FLIP_X) {
            res = (s16)(((x1 - 4) * 8) / sx);
        } else {
            res = (s16)((-x0 * 8) / sx);
        }
        texU0 = res;
        x0 = 0;
    } else {
        s32 res;
        if (flags & F5_LAYER_FLAG_FLIP_X) {
            s32 x0_4 = x0 + 4;
            res = (s16)(((x1 - x0_4) * 8) / sx);
        } else {
            res = 0;
        }
        texU0 = res;
    }

    if (y0 < 0) {
        s32 res;
        if (flags & F5_LAYER_FLAG_FLIP_Y) {
            res = (s16)(((y1 - 4) * 8) / sy);
        } else {
            res = (s16)((-y0 * 8) / sy);
        }
        texV0 = res;
        y0 = 0;
    } else {
        s32 res;
        if (flags & F5_LAYER_FLAG_FLIP_Y) {
            s32 y0_4 = y0 + 4;
            res = (s16)(((y1 - y0_4) * 8) / sy);
        } else {
            res = 0;
        }
        texV0 = res;
    }

    if (x1 > clip_w) {
        x1 = clip_w;
    }
    if (y1 > clip_h) {
        y1 = clip_h;
    }

    {
        Gfx *cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        F5_PTR_CELL(Gfx) *wm_q = &dl_capacity_watermark;
        if (cur + 1 >= F5_PTR_LOAD(wm_q, Gfx)) {
            s32 lane;
            DisplayListChunk *chunk;
            cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            cur->words.dl_arg_word = 0;
            lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            } else {
                DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(wm_q, Gfx, &chunk->cmds[31]);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], Gfx, (Gfx *)chunk);
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, chunk->cmds);
        }
    }

    gfx = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    pc_gfx_tag_texrect_mode((u32)gfx & F5_SEG_ADDR_MASK, g_pc_quad_texrect_mode);
    {
        u32 hi = (x1 & F5_G_COORD_12BIT_MASK) << 12;
        u32 lo = (y1 & F5_G_COORD_12BIT_MASK) | G_TEXRECT;
        gfx[0].words.dl_cmd_word = hi | lo;
    }
    gfx[0].words.dl_arg_word = ((x0 & F5_G_COORD_12BIT_MASK) << 12) | (y0 & F5_G_COORD_12BIT_MASK);
    gfx[1].words.dl_cmd_word = (texU0 << 16) | (texV0 & F5_U16_MASK);
    gfx[1].words.dl_arg_word = ((flags & F5_LAYER_FLAG_FLIP_X) ? ((u32)(-1024.0f / sx) << 16) : ((u32)(1024.0f / sx) << 16))
                             | ((flags & F5_LAYER_FLAG_FLIP_Y) ? ((u32)(-1024.0f / sy) & F5_U16_MASK) : ((u32)(1024.0f / sy) & F5_U16_MASK));
    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 2);
}

u32 stamp_tag_sweep(void)
{
    u32 i;
    g_dl_stamp_gen_tag++;
    if (g_dl_stamp_gen_tag == 0)
    {
        g_dl_stamp_gen_tag = 1;
    }
    for (i = 0; i < coldtbl_ptr.stamp_sweep_count; i++)
    {
        F5_PTR(u8, stamp_table_heads_ptr[1])[stamp_tag_cursor_a++] = 0;
        F5_PTR(u8, stamp_table_heads[1])[stamp_tag_cursor_b++] = 0;
        if (stamp_tag_cursor_a == coldtbl_ptr.stamp_count)
        {
            stamp_tag_cursor_a = 0;
        }
        if (stamp_tag_cursor_b == coldtbl_ptr.stamp_count)
        {
            stamp_tag_cursor_b = 0;
        }
    }
    return emit_base_statics_ptr_w;
}

void stamp_bucket_writer(HobNode *obj, u8 *out_opaque, u8 *out_alpha) {
    StampLink *cursor = stamp_tag_sweep();
    MeshChunk *chunk;
    *out_alpha = 0;
    *out_opaque = 0;
    for (chunk = ((MeshChunk *)F5_PTR(void, obj->desc)); chunk != 0; chunk = F5_PTR(struct MeshChunk, chunk->next)) {
        MeshPrim *prim = F5_PTR(MeshPrim, chunk->prims);
        u32 i;
        for (i = 0; i < chunk->prim_count; i++) {
            if (!(prim->flags & F5_PRIM_FLAG_SKIP)) {
                s32 slot = prim->mat_idx;
                StampLink *link;
                u8 *sb_tags;
                if (((TexMatEntryStampBucketWriter *)texmat_table)[slot].flags & 1) {
                    slot = ((TexMatEntryStampBucketWriter *)texmat_table)[slot].mat_id + 1;
                } else {
                    slot = 0;
                }
                link = cursor++;
                link->rec = (u32)prim;
                if (prim->flags & 2) {
                    sb_tags = F5_PTR(u8, stamp_table_heads[1]);
                    if (sb_tags[slot] == g_dl_stamp_gen_tag) {
                        link->next = (u32)F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], slot, StampLink);
                    } else {
                        link->next = 0;
                        sb_tags[slot] = g_dl_stamp_gen_tag;
                    }
                    F5_PTR_IDX_STORE((u32)stamp_table_heads[0], slot, StampLink, link);
                    *out_alpha = 1;
                } else {
                    sb_tags = F5_PTR(u8, stamp_table_heads_ptr[1]);
                    if (sb_tags[slot] == g_dl_stamp_gen_tag) {
                        link->next = (u32)F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], slot, StampLink);
                    } else {
                        link->next = 0;
                        sb_tags[slot] = g_dl_stamp_gen_tag;
                    }
                    F5_PTR_IDX_STORE((u32)stamp_table_heads_ptr[0], slot, StampLink, link);
                    *out_opaque = 1;
                }
            }
            prim = (MeshPrim *)((u8 *)prim + ((prim->stride_word & F5_PRIM_STRIDE_WORD_MASK) >> 22));
        }
    }
}

void tile_stream_emit(void *ctxWord, HobNode *obj, u8 hasOpaqueFlag, void *pFallbackObj)
{
    u8 has_opaque;
    u8 has_xlu;
    u8 memo_a;
    u8 memo_b;
    u32 prev_mode;
    u32 pad_flag;
    u32 obj_flags;
    F5_PTR_CELL(Gfx) wm;
    Gfx *cur;
    s32 prev_mat;
    u32 slot;
    StampLinkTileStreamEmit *link;
    MeshPrim *prim;
    u32 mat_idx;
    obj->frame_id = coldtbl_ptr.frame_counter;
    {
        u32 flags = obj->flags;
        if (flags & 8)
        {
            s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            obj->xlu_chunk_head =(u32)( 0);
            obj->flags = flags | F5_OBJ_FLAG_CACHED_DL;
            obj->opaque_chunk_head =(u32)( 0);
            g_dl_lane_head_ptr_slots[lane] = (u32)&obj->opaque_chunk_head;
            g_dl_lane_tail_ptr_slots[lane] = (u32)((Gfx **)&dl_renderer_table_second[lane]);
            dl_lane_a_chunk_head_ptrs[lane] = (u32)&obj->xlu_chunk_head;
            g_dl_pool_a_lane_tail_ptr_slots[lane] = (u32)((Gfx **)&dl_renderer_table_first[lane]);
        }
    }
    stamp_bucket_writer(obj, &has_opaque, &has_xlu);
    obj_flags = obj->flags;
    pad_flag = (obj_flags & 8) ? ((u32) (&obj->u2c.slot.inst_slot_idx)) : (0);
    if (has_opaque != 0)
    {
        DisplayListChunk *chunk;
        {
            F5_PTR_CELL(Gfx) *wm_p = &wm;
            s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk)) == 0)
            {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            }
            else
            {
                DisplayListChunk *tail = (DisplayListChunk *) F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx));
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            cur = chunk->cmds;
            chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(wm_p, Gfx, &chunk->cmds[31]);
            F5_PTR_STORE(&obj->dl_opaque, Gfx, cur);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx), (F5_PTR_CELL(Gfx) *) chunk);
        }
        if (hasOpaqueFlag != 0)
        {
            child_link_walk(obj, cur, ctxWord, 0, (pFallbackObj != 0) ? (pFallbackObj) : (obj));
        }
        cur = dl_second_ctx_chunk_append(cur);
        if (obj->flags & F5_OBJ_FLAG_COMPACT_VTX)
        {
            Gfx *p = cur++;
            p->words.dl_cmd_word = F5_G_MW_SEG_OBJ_BASE;
            p->words.dl_arg_word = obj->moveword_arg;
        }
        cur = rsp_render_state_block_build(cur, obj_flags, &memo_a, &memo_b);
        {
            prev_mat = -1;
            for (slot = 0; slot < coldtbl_ptr.stamp_count; slot++)
            {
                if (F5_PTR(u8, stamp_table_heads_ptr[1])[slot] == g_dl_stamp_gen_tag)
                {
                    link = F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], slot, StampLinkTileStreamEmit);
                    prim = F5_PTR(MeshPrim, link->rec);
                    mat_idx = prim->mat_idx;
                    {
                        InstRec *inst = &((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id];
                    }
                    if (mat_idx != prev_mat)
                    {
                        cur = bucket_dl_emit(cur, mat_idx, obj_flags, ((prim->flags & 4) == 0) << 2, &memo_b, &memo_a, pad_flag, &wm, prim->flags >> 16);
                        if (prev_mat != (-1))
                        {
                            if ((obj->render_flags & F5_RFLAG_TEX_BUCKET_EN) && (((((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].mat_id].flags & F5_TEX_FLAG_TINT)) || ((((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id].flags & F5_TEX_FLAG_TINT))))
                            {
                                dl_prim_group_flush();
                                cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
                                if (!(obj->flags & F5_OBJ_FLAG_STATIC_DL))
                                {
                                    dl_matrix_cmd_pair_emit(obj);
                                    cur = cblift_guarded_assign_site(cur, obj, &wm, dl_cmd_state_block.mode_byte);
                                }
                            }
                        }
                        else
                        {
                            cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
                            cur = cblift_guarded_assign_site(cur, obj, &wm, coldtbl_ptr.cblift_mode);
                            prev_mode = ~prim->flags;
                        }
                        prev_mat = mat_idx;
                    }
                    do
                    {
                        cur = dl_mesh_prim_emit(cur, F5_PTR(MeshPrim, link->rec), obj, &prev_mode, &wm);
                        link = F5_PTR(StampLinkTileStreamEmit, link->next);
                    }
                    while (link != 0);
                }
            }

        }
        dl_prim_group_flush();
        dl_matrix_cmd_pair_emit(obj);
        cur->words.dl_cmd_word = G_ENDDL;
        cur->words.dl_arg_word = 0;
    }
    else
    {
        F5_PTR_STORE(&obj->dl_opaque, Gfx, 0);
    }
    if (has_xlu != 0)
    {
        DisplayListChunk *chunk;
        {
            F5_PTR_CELL(Gfx) *wm_p = &wm;
            s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk)) == 0)
            {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            }
            else
            {
                DisplayListChunk *tail = (DisplayListChunk *) F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx));
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            cur = chunk->cmds;
            chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(wm_p, Gfx, &chunk->cmds[31]);
            F5_PTR_STORE(&obj->dl_xlu, Gfx, cur);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx), (F5_PTR_CELL(Gfx) *) chunk);
        }
        if (hasOpaqueFlag != 0)
        {
            child_link_walk(obj, cur, ctxWord, 1, (pFallbackObj != 0) ? (pFallbackObj) : (obj));
        }
        cur = dl_second_ctx_chunk_append(cur);
        if (obj->flags & F5_OBJ_FLAG_COMPACT_VTX)
        {
            Gfx *p = cur++;
            p->words.dl_cmd_word = F5_G_MW_SEG_OBJ_BASE;
            p->words.dl_arg_word = obj->moveword_arg;
        }
        cur = rsp_render_state_block_build(cur, obj_flags, &memo_a, &memo_b);
        {
            prev_mat = -1;
            for (slot = 0; slot < coldtbl_ptr.stamp_count; slot++)
            {
                if (F5_PTR(u8, stamp_table_heads[1])[slot] == g_dl_stamp_gen_tag)
                {
                    link = F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], slot, StampLinkTileStreamEmit);
                    prim = F5_PTR(MeshPrim, link->rec);
                    mat_idx = prim->mat_idx;
                    {
                        InstRec *inst = &((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id];
                    }
                    if (mat_idx != prev_mat)
                    {
                        cur = material_stamp_pair_emit(cur, mat_idx, obj_flags, ((prim->flags & 4) == 0) << 2, &memo_b, pad_flag, &wm, prim->flags >> 16);
                        if (prev_mat != (-1))
                        {
                            if ((((obj->render_flags >> 9) & 1) & (prev_mat != (-1))) && (((((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].mat_id].flags & F5_TEX_FLAG_TINT)) || ((((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id].flags & F5_TEX_FLAG_TINT))))
                            {
                                dl_prim_group_flush();
                                cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
                                if (!(obj->flags & F5_OBJ_FLAG_STATIC_DL))
                                {
                                    dl_matrix_cmd_pair_emit(obj);
                                    cur = cblift_guarded_assign_site(cur, obj, &wm, dl_cmd_state_block.mode_byte);
                                }
                            }
                        }
                        else
                        {
                            cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
                            cur = cblift_guarded_assign_site(cur, obj, &wm, 0);
                            prev_mode = ~prim->flags;
                        }
                        prev_mat = mat_idx;
                    }
                    do
                    {
                        cur = dl_mesh_prim_emit(cur, F5_PTR(MeshPrim, link->rec), obj, &prev_mode, &wm);
                        link = F5_PTR(StampLinkTileStreamEmit, link->next);
                    }
                    while (link != 0);
                }
            }

        }
        dl_prim_group_flush();
        dl_matrix_cmd_pair_emit(obj);
        cur->words.dl_cmd_word = G_ENDDL;
        cur->words.dl_arg_word = 0;
    }
    else
    {
        F5_PTR_STORE(&obj->dl_xlu, Gfx, 0);
    }
    dl_parity_buffer_set_activate();
}

void thng_build_dispatch(u32 ctxHandleWord, HobNode *thngRec) {
    u32 recFlagsWord;
    u32 recFlagsWordB;
    u32 thngFlagsWord;
    u32 stateWord;
    HobNode *pHobNode;

    thngFlagsWord = thngRec->flags;
    if (thngFlagsWord & 4) {
        pHobNode = F5_PTR_GET(thngRec->target, HobNode);
        if (commit_generation_counter == pHobNode->frame_id) {
emit_cached_dl:
            if (pHobNode->dl_opaque != 0) {
                child_link_walk(pHobNode, pHobNode->dl_opaque, F5_PTR(void, ctxHandleWord), 0U, thngRec);
            }
            if (pHobNode->dl_xlu != 0) {
                child_link_walk(pHobNode, pHobNode->dl_xlu, F5_PTR(void, ctxHandleWord), 1U, thngRec);
            }
            return;
        }
        recFlagsWord = pHobNode->flags;
        if (recFlagsWord & F5_OBJ_FLAG_CACHED_DL) {
            goto emit_cached_dl;
        }
        g_dl_prim_depth_word = F5_DEFAULT_PRIM_DEPTH;
        if ((s32)recFlagsWord < 0) {
            dl_seg_record_append(pHobNode);
        } else if (recFlagsWord & F5_OBJ_FLAG_LAYER_2D) {
            bucket_record_emit(ctxHandleWord, pHobNode);
        } else if (recFlagsWord & F5_OBJ_FLAG_HOB_MODEL) {
            hob_model_dl_emit(ctxHandleWord, (HobBuilderObj *)pHobNode);
        } else if (recFlagsWord & F5_OBJ_FLAG_SPRITE) {
            actor_node_builder((void *)ctxHandleWord, pHobNode);
        } else {
            tile_stream_emit(F5_PTR(void, ctxHandleWord), pHobNode, 1U, thngRec);
        }
        F5_BE_U32_HI16_OR_EQ(pHobNode->u2c.state_word, F5_HOB_STATE_FLAG_QUEUED);
    } else if ((thngFlagsWord & F5_OBJ_FLAG_CACHE_MASK) == F5_OBJ_FLAG_CACHE_MASK) {
        pHobNode = thngRec;
        goto emit_cached_dl;
    } else {
        stateWord = thngRec->u2c.state_word;
        if (F5_BE_U32_HI16_MASK(stateWord, F5_HOB_STATE_FLAG_QUEUED)) {
            *(s32 *)&thngRec->u2c.state_word = F5_BE_U32_HI16_CLEAR(stateWord, 0x2000U);
            if (commit_generation_counter == thngRec->frame_id) {
                pHobNode = F5_PTR_GET(thngRec->target, HobNode);
                goto emit_cached_dl;
            }
        }
        recFlagsWordB = thngRec->flags;
        g_dl_prim_depth_word = F5_DEFAULT_PRIM_DEPTH;
        if ((s32)recFlagsWordB < 0) {
            dl_seg_record_append(thngRec);
            return;
        }
        if (recFlagsWordB & F5_OBJ_FLAG_LAYER_2D) {
            bucket_record_emit(ctxHandleWord, thngRec);
            return;
        }
        if (recFlagsWordB & F5_OBJ_FLAG_HOB_MODEL) {
            hob_model_dl_emit(ctxHandleWord, (HobBuilderObj *)thngRec);
            return;
        }
        if (recFlagsWordB & F5_OBJ_FLAG_SPRITE) {
            actor_node_builder((void *)ctxHandleWord, thngRec);
        } else {
            tile_stream_emit(F5_PTR(void, ctxHandleWord), thngRec, 1U, 0);
        }
    }
}

void child_link_walk(HobNode *pChildObj, Gfx *linkValuePtr, void *pTransform_v, u8 condFlagByte, void *entryFieldCPtr) {
    s32 linkValueWord = (s32)linkValuePtr;
    s32 entryFieldCWord = (s32)entryFieldCPtr;
    Transform *pTransform = (Transform *)pTransform_v;
    f32 tmp[16];
    f32 mtx[4][4];
    s32 i;
    f32 val;
    s32 idx;
    DlSegRec *entry;
    s32 role;
    u32 cond;

    cond = condFlagByte;
    if (cond != 0) {
        cond = (((s32)pChildObj->render_flags) & F5_RFLAG_NO_CHILD_CULL) ? 0 : cond;
    }
    if (cond != 0) {
        if (child_link_frame_count < 0x80) {
            pChildObj->dl_xlu = linkValueWord;
            if (((s32)pChildObj->flags) & F5_OBJ_FLAG_Z_SORT_XLU) {
                val = (f32)(s32)pChildObj->xlu_sort_bucket;
            } else {
                val = pTransform->pos[2] * 256.0f * 0.001953125f;
            }
            i = (s32)val;
            idx = (i < 0) ? 0 : ((i >= 0x40) ? 0x3F : i);
            {
                LinkNode *base = child_link_walk_entries;
                s32 nodeOff = child_link_frame_count * (s32)sizeof(LinkNode);
                u16 next_cnt = child_link_frame_count + 1;
                SegBuckets *segBuckets = g_dl_seg_buckets;
                s32 idx_off = idx * (s32)sizeof(u32);
                s32 flags = ((s32)pChildObj->render_flags);
                union {
                    F5Ptr32 ptr;
                    u16 alias_u16;
                }
                *head = (void *)((unsigned long)segBuckets + (idx_off + dl_segment_count * (s32)sizeof(SegBuckets)));
                LinkNode *prev = F5_PTR(LinkNode, head->ptr);
                LinkNode *node = &base[child_link_frame_count];
                entry = (DlSegRec *)&child_link_walk_entries[child_link_frame_count].entry;
                head->ptr = (F5Ptr32)(u32)node;
                (void)nodeOff;
                child_link_frame_count = next_cnt;
                entry->dl_start_addr = linkValueWord;
                entry->mtx_a = ring_write_cursor;
                node->next = (u32)prev;
                if (!(flags & 2)) {
                    if (flags & F5_OBJ_FLAG_COMPACT_VTX) {
                        role = g_dl_cur_rsp_mtx_ptr;
                    } else {
                        role = 0;
                    }
                } else {
                    role = g_dl_parent_rsp_mtx_ptr;
                }
                entry->mtx_b = role;
                entry->desc =(u32)F5_PTR(SegDesc, entryFieldCWord);
            }
        } else {
            return;
        }
    } else if (frame_seg_counter < 0x200) {
        s32 cur;
        s32 flags2;
        entry = &g_dl_seg_records[frame_seg_counter];
        cur = ring_write_cursor;
        flags2 = ((s32)pChildObj->render_flags);
        pChildObj->dl_opaque = linkValueWord;
        frame_seg_counter++;
        entry->dl_start_addr = linkValueWord;
        entry->mtx_a = cur;
        if (!(flags2 & 2)) {
            if (flags2 & F5_OBJ_FLAG_COMPACT_VTX) {
                role = g_dl_cur_rsp_mtx_ptr;
            } else {
                role = 0;
            }
        } else {
            role = g_dl_parent_rsp_mtx_ptr;
        }
        entry->mtx_b = role;
        entry->desc =(u32)F5_PTR(SegDesc, entryFieldCWord);
    } else {
        return;
    }

    if (((s32)pChildObj->flags) & F5_OBJ_FLAG_ALPHA_PASS) {
        /* PC_PORT: Guard against overflowing g_dl_child_link_bufs (expanded to 256 matrices). */
        if (child_link_ring_count >= 256) {
            return;
        }
        s32 cur_c;
        s32 cnt;
        for (i = 0; i < 3; i++) {
            tmp[0] = pTransform->matrix[0][i];
            tmp[1] = pTransform->matrix[1][i];
            tmp[2] = pTransform->matrix[2][i];
            vec3_normalize(tmp);
            mtx[0][i] = tmp[0];
            mtx[1][i] = tmp[1];
            mtx[2][i] = tmp[2];
            mtx[3][i] = 0.0f;
        }
        mtx[3][3] = 0.0f;
        mtx[0][3] = pTransform->pos[0];
        mtx[1][3] = pTransform->pos[1];
        mtx[2][3] = pTransform->pos[2];
        rsp_matrix_pack(child_link_cursor, mtx);
        cur_c = child_link_cursor;
        cnt = child_link_ring_count;
        entry->mtx_b = cur_c;
        cur_c += F5_MTX_BYTES;
        child_link_ring_count = cnt + 1;
        child_link_cursor = cur_c;
    }
}

inline static Gfx *dl_alloc_chunk_out(F5_PTR_CELL(Gfx) *wm)
{
    s32 _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *_chunk = dl_chunk_pop();
    Gfx *_cmds;
    if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == 0)
    {
        F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
        _chunk->prev = (F5Ptr32)0;
    }
    else
    {
        DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
        _tail->next = (F5Ptr32)(u32)_chunk;
        _chunk->prev = (F5Ptr32)(u32)_tail;
    }
    _cmds = _chunk->cmds;
    _chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(wm, Gfx, &_chunk->cmds[31]);
    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, _cmds);
    return _cmds;
}

inline static void dl_alloc_chunk_glob(F5_PTR_CELL(Gfx) *wm)
{
    s32 _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *_chunk = dl_chunk_pop();
    if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == 0)
    {
        F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
        _chunk->prev = (F5Ptr32)0;
    }
    else
    {
        DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
        _tail->next = (F5Ptr32)(u32)_chunk;
        _chunk->prev = (F5Ptr32)(u32)_tail;
    }
    _chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(wm, Gfx, &_chunk->cmds[31]);
    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
}

inline static void dl_check_glob_fn(void)
{
    if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
    {
        Gfx *_c = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        _c->words.dl_cmd_word = F5_G_CHUNK_LINK;
        _c->words.dl_arg_word = 0;
        dl_alloc_chunk_glob(_wm);
    }
}

inline static void vtx_flush(void)
{
    u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
    u32 masked = (span_bytes & F5_RSP_DMA_ALIGN8_MASK) - 1;
    Gfx *p = dl_cmd_cursor_b_pp.group_gfx;
    u32 w0;
    if (span_bytes != 0)
    {
        w0 = (masked & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_VTX_BASE;
    }
    else
    {
        w0 = F5_G_DMA_VTX_BASE;
    }
    p->words.dl_cmd_word = w0;
    p->words.dl_arg_word = (((u32) dl_cmd_cursor_b_pp.vtx_count) << 24) | (((u32) dl_cmd_cursor_b_pp.vtx_base) & F5_SEG_ADDR_MASK);
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0)
    {
        vtx_cache_gen_w = 1;
    }
}

inline static Gfx *vtx_push(Gfx *dl, u16 *out_idx, VtxBytes *src)
{
    if ((F5_RSP_VTX_BATCH_CAP - dl_cmd_cursor_b_pp.vtx_count) <= 0)
    {
        u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
        u32 masked = (span_bytes & F5_RSP_DMA_ALIGN8_MASK) - 1;
        Gfx *p = dl_cmd_cursor_b_pp.group_gfx;
        u32 w0;
        if (span_bytes != 0)
        {
            w0 = (masked & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_VTX_BASE;
        }
        else
        {
            w0 = F5_G_DMA_VTX_BASE;
        }
        p->words.dl_cmd_word = w0;
        p->words.dl_arg_word = (((u32) dl_cmd_cursor_b_pp.vtx_count) << 24) | (((u32) dl_cmd_cursor_b_pp.vtx_base) & F5_SEG_ADDR_MASK);
        vtx_cache_gen_w++;
        if (vtx_cache_gen_w == 0)
        {
            vtx_cache_gen_w = 1;
        }
        dl = dl_group_open_both_ctx(dl);
    }
    ((VtxBytes *) dl_cmd_cursor_b_pp.vtx_base)[dl_cmd_cursor_b_pp.vtx_count] = *src;
    *out_idx = dl_cmd_cursor_b_pp.vtx_count++;
    return dl;
}

inline static void emit_sprite_quad(SpriteRec *rec, u16 *vtx_idx_p, s32 inst_idx, u8 tri_flags)
{
    if ((F5_PTR_GET(dl_write_cursor_ptr, Gfx) + 4) > F5_PTR_GET(dl_capacity_watermark, Gfx))
    {
        Gfx *_c = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        _c->words.dl_cmd_word = F5_G_CHUNK_LINK;
        _c->words.dl_arg_word = 0;
        dl_alloc_chunk_glob(_wm);
    }
    if (rec->flags & F5_TEX_FLAG_POINT_FILT)
    {
        Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        u32 v5 = (((*vtx_idx_p) * 5) & F5_U8_MASK_U) << 8;
        u32 w0_base = tri_flags | F5_G_TRI_BATCH;
        out[0].words.dl_cmd_word = v5 | w0_base;
        out[0].words.dl_arg_word = F5_SPRITE_BATCH_TAG;
        out[1].words.dl_cmd_word = ((coldtbl_ptr.color_rgb[0] << 24) | (coldtbl_ptr.color_rgb[1] << 16)) | (coldtbl_ptr.color_rgb[2] << 8);
        out[1].words.dl_arg_word = (((u32) (rec->width * 256.0f)) << 16) | (((u32) (rec->height * 256.0f)) & F5_U16_MASK_U);
        out[2].words.dl_cmd_word = (((InstRec *)inst_rec_tbl)[inst_idx].w << 21) | (((InstRec *)inst_rec_tbl)[inst_idx].h << 5);
        out[2].words.dl_arg_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair1_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair1_lo;
        out[3].words.dl_cmd_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair2_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair2_lo;
        out[3].words.dl_arg_word = (((rec->red << 24) | (rec->green << 16)) | (rec->blue << 8)) | rec->alpha;
    }
    else
    {
        Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        u32 v5 = (((*vtx_idx_p) * 5) & F5_U8_MASK_U) << 8;
        u32 w0_base = tri_flags | F5_G_TRI_BATCH;
        out[0].words.dl_cmd_word = v5 | w0_base;
        out[0].words.dl_arg_word = F5_SPRITE_BATCH_TAG;
        out[1].words.dl_cmd_word = ((coldtbl_ptr.color_rgb[0] << 24) | (coldtbl_ptr.color_rgb[1] << 16)) | (coldtbl_ptr.color_rgb[2] << 8);
        out[1].words.dl_arg_word = (((u32) (rec->width * 256.0f)) << 16) | (((u32) (rec->height * 256.0f)) & F5_U16_MASK_U);
        out[2].words.dl_cmd_word = (((InstRec *)inst_rec_tbl)[inst_idx].w << 21) | (((InstRec *)inst_rec_tbl)[inst_idx].h << 5);
        out[2].words.dl_arg_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair1_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair1_lo;
        out[3].words.dl_cmd_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair2_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair2_lo;
        out[3].words.dl_arg_word = F5_RGBA_WHITE;
    }
    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 4);
}

void bucket_record_emit(u32 emitFlagsWord, HobNode *obj)
{
    u8 has_b_opaque;
    u8 has_b_alpha;
    u8 has_a_opaque;
    u8 has_a_alpha;
    u16 min_bucket;
    u16 max_bucket;
    u8 memo_b;
    u8 memo_a;
    u16 vtx_idx;
    u32 mode_flags;
    u32 obj_flags;
    u32 i;
    s32 bi;
    s32 prev_mat;
    s32 inst_idx;
    StampLinkBucketRecordEmit *link;
    SpriteRec *rec;
    u8 tri_flags;
    obj->frame_id = coldtbl_ptr.frame_counter;
    obj_flags = obj->flags;
    if (obj_flags & 8)
    {
        s32 lane;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        obj->xlu_chunk_head = 0;
        obj->opaque_chunk_head = 0;
        obj->flags = obj_flags | F5_OBJ_FLAG_CACHED_DL;
        g_dl_lane_head_ptr_slots[lane] = (u32)&obj->opaque_chunk_head;
        g_dl_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_second[lane]);
        dl_lane_a_chunk_head_ptrs[lane] = (u32)&obj->xlu_chunk_head;
        g_dl_pool_a_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_first[lane]);
    }
    mode_flags = obj->flags | F5_OBJ_FLAG_HOB_MODE_BITS;
    walk_sprite_rec_chain(obj, emitFlagsWord, &has_b_opaque, &has_b_alpha, &has_a_opaque, &has_a_alpha, &min_bucket, &max_bucket);
    if ((has_b_alpha != 0) || (has_b_opaque != 0))
    {
        Gfx *cmds;
        {
            cmds = dl_alloc_chunk_out(&dl_capacity_watermark);
        }
        child_link_walk(obj, cmds, F5_PTR(void, emitFlagsWord), 0, obj);
        {
            Gfx *c = rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), mode_flags, &memo_b, &memo_a);
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, c);
            if (c >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                c->words.dl_cmd_word = F5_G_CHUNK_LINK;
                c->words.dl_arg_word = 0;
                dl_alloc_chunk_glob(_wm);
            }
        }
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
            p->words.dl_arg_word = F5_G_CLR_CULL_BACK;
        }
        if (has_b_opaque != 0)
        {
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
            for (i = 0; i < coldtbl_ptr.stamp_count; i++)
            {
                if (F5_PTR(u8, stamp_table_heads_ptr[1])[i] == g_dl_stamp_gen_tag)
                {
                    link = F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], i, StampLinkBucketRecordEmit);
                    F5_PTR_SET(dl_write_cursor_ptr, Gfx, bucket_dl_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), F5_PTR(SpriteRec, link->rec)->mat_idx, mode_flags, 2, &memo_a, &memo_b, 0, &dl_capacity_watermark, 0));
                    inst_idx = i - 1;
                    do
                    {
                        rec = F5_PTR(SpriteRec, link->rec);
                        if (!(rec->flags & 3))
                        {
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, vtx_push(F5_PTR_GET(dl_write_cursor_ptr, Gfx), &vtx_idx, &rec->vtx));
                            {
                                u16 fl = rec->flags;
                                tri_flags = (fl >> 10) & 1;
                                if (fl & F5_OBJ_FLAG_SPRITE)
                                {
                                    tri_flags |= 2;
                                }
                                if (fl & F5_OBJ_FLAG_Z_SORT_XLU)
                                {
                                    tri_flags |= 4;
                                }
                            }
                            emit_sprite_quad(rec, &vtx_idx, inst_idx, tri_flags);
                        }
                        link = F5_PTR(StampLinkBucketRecordEmit, link->next);
                    }
                    while (link != 0);
                }
            }

            vtx_flush();
        }
        if (has_b_alpha != 0)
        {
            dl_check_glob_fn();
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_DMA_MTX_MAIN;
                p->words.dl_arg_word = ((coldtbl_ptr.pos_scale_en != 0) ? (bucket_ring_cursor) : ((u32) packed_proj_mtx_handle_w)) & F5_SEG_ADDR_MASK;
            }
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
            for (i = 0; i < coldtbl_ptr.stamp_count; i++)
            {
                if (F5_PTR(u8, stamp_table_heads_ptr[1])[i] == g_dl_stamp_gen_tag)
                {
                    link = F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], i, StampLinkBucketRecordEmit);
                    F5_PTR_SET(dl_write_cursor_ptr, Gfx, bucket_dl_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), F5_PTR(SpriteRec, link->rec)->mat_idx, mode_flags, F5_MAT_EMIT_MODE_STD, &memo_a, &memo_b, 0, &dl_capacity_watermark, 0));
                    do
                    {
                        SpriteRec *rec = F5_PTR(SpriteRec, link->rec);
                        if (rec->flags & 3)
                        {
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, texmat_cell_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), rec, emitFlagsWord));
                        }
                        link = F5_PTR(StampLinkBucketRecordEmit, link->next);
                    }
                    while (link != 0);
                }
            }

            vtx_flush();
        }
        dl_check_glob_fn();
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = G_RDPPIPESYNC;
            p->words.dl_arg_word = 0;
        }
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;
    }
    else
    {
        obj->dl_opaque = 0;
    }
    if ((has_a_alpha != 0) || (has_a_opaque != 0))
    {
        Gfx *cmds;
        {
            cmds = dl_alloc_chunk_out(&dl_capacity_watermark);
        }
        child_link_walk(obj, cmds, F5_PTR(void, emitFlagsWord), 1, obj);
        {
            Gfx *c = rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), mode_flags, &memo_b, &memo_a);
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, c);
            if (c >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                c->words.dl_cmd_word = F5_G_CHUNK_LINK;
                c->words.dl_arg_word = 0;
                dl_alloc_chunk_glob(_wm);
            }
        }
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
            p->words.dl_arg_word = F5_G_CLR_CULL_BACK;
        }
        if (has_a_opaque != 0)
        {
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--)
            {
                if (F5_PTR(u8, stamp_table_heads[1])[bi] == g_dl_stamp_gen_tag)
                {
                    link = F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], bi, StampLinkBucketRecordEmit);
                    do
                    {
                        rec = F5_PTR(SpriteRec, link->rec);
                        if (!(rec->flags & 3))
                        {
                            i = rec->mat_idx;
                            if ((s32) i != prev_mat)
                            {
                                F5_PTR_SET(dl_write_cursor_ptr, Gfx, material_stamp_pair_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), i, mode_flags, 2, &memo_a, 0, &dl_capacity_watermark, 0));
                                prev_mat = i;
                            }
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, vtx_push(F5_PTR_GET(dl_write_cursor_ptr, Gfx), &vtx_idx, &rec->vtx));
                            inst_idx = ((TexMatEntryBucketRecordEmit *)texmat_table)[prev_mat].mat_id;
                            {
                                u16 fl = rec->flags;
                                tri_flags = (fl >> 10) & 1;
                                if (fl & F5_OBJ_FLAG_SPRITE)
                                {
                                    tri_flags |= 2;
                                }
                                if (fl & F5_OBJ_FLAG_Z_SORT_XLU)
                                {
                                    tri_flags |= 4;
                                }
                            }
                            emit_sprite_quad(rec, &vtx_idx, inst_idx, tri_flags);
                        }
                        link = F5_PTR(StampLinkBucketRecordEmit, link->next);
                    }
                    while (link != 0);
                }
            }

            vtx_flush();
        }
        if (has_a_alpha != 0)
        {
            dl_check_glob_fn();
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_DMA_MTX_MAIN;
                p->words.dl_arg_word = ((coldtbl_ptr.pos_scale_en != 0) ? (bucket_ring_cursor) : ((u32) packed_proj_mtx_handle_w)) & F5_SEG_ADDR_MASK;
            }
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--)
            {
                if (F5_PTR(u8, stamp_table_heads[1])[bi] == g_dl_stamp_gen_tag)
                {
                    link = F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], bi, StampLinkBucketRecordEmit);
                    do
                    {
                        rec = F5_PTR(SpriteRec, link->rec);
                        if (rec->flags & 3)
                        {
                            i = rec->mat_idx;
                            if ((s32) i != prev_mat)
                            {
                                F5_PTR_SET(dl_write_cursor_ptr, Gfx, material_stamp_pair_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), i, mode_flags, F5_MAT_EMIT_MODE_STD, &memo_a, 0, &dl_capacity_watermark, 0));
                                prev_mat = i;
                            }
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, texmat_cell_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), rec, emitFlagsWord));
                        }
                        link = F5_PTR(StampLinkBucketRecordEmit, link->next);
                    }
                    while (link != 0);
                }
            }

            vtx_flush();
        }
        dl_check_glob_fn();
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = G_RDPPIPESYNC;
            p->words.dl_arg_word = 0;
        }
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;
    }
    else
    {
        obj->dl_xlu = 0;
    }
    dl_parity_buffer_set_activate();
}

static __inline__ Gfx *emit_vtx(Gfx *dl, u16 *out_idx, VtxPos *src) {
    if (F5_RSP_VTX_BATCH_CAP - dl_cmd_cursor_b_pp.vtx_count <= 0) {
        u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
        u32 masked = (span_bytes & F5_RSP_DMA_ALIGN8_MASK) - 1;
        Gfx *p = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
        u32 w0;
        if (span_bytes != 0) {
            w0 = (masked & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_VTX_BASE;
        } else {
            w0 = F5_G_DMA_VTX_BASE;
        }
        p->words.dl_cmd_word = w0;
        p->words.dl_arg_word = ((u32)dl_cmd_cursor_b_pp.vtx_count << 24) | ((u32)dl_cmd_cursor_b_pp.vtx_base & F5_SEG_ADDR_MASK);
        vtx_cache_gen_w++;
        if (vtx_cache_gen_w == 0) {
            vtx_cache_gen_w = 1;
        }
        dl = dl_group_open_both_ctx(dl);
    }
    ((VtxPos *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base))[dl_cmd_cursor_b_pp.vtx_count] = *src;
    *out_idx = dl_cmd_cursor_b_pp.vtx_count++;
    return dl;
}

#define DL_CHECK_4(cur, wm, end) \
    if ((end) > *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_CELL(DisplayListChunk) *_slot; \
        (cur)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[_lane]; \
        (cur) = _chunk->cmds; \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, _chunk->cmds + 31); \
        F5_PTR_STORE(_slot, DisplayListChunk, _chunk); \
    }
Gfx *texmat_cell_consumer(Gfx *dl, TexMatRec *rec, void *mtx) {
    u16 idx[32];
    VtxPos vtx[8];
    F5Vec3fPadded pos_xf;
    F5Vec3fPadded pos_in;
    F5Vec3fPadded dir_xf;
    F5Vec3fPadded dir_in;
    f32 cos_a;
    f32 sin_a;
    f32 w;
    f32 h;
    f32 w0;
    f32 h0;
    u16 flags;

    pos_in.x = (f32)rec->pos_x * FX_INV_256;
    pos_in.y = (f32)rec->pos_y * FX_INV_256;
    pos_in.z = (f32)rec->pos_z * FX_INV_256;
    math_scalar_util_4(mtx, &pos_in, &pos_xf);

    if (coldtbl_ptr.pos_scale_en != 0) {
        pos_xf.x *= 32.0f;
        pos_xf.y *= 32.0f;
        pos_xf.z *= 32.0f;
    }

    flags = rec->flags;
    if (flags & 2) {
        dir_in.x = (f32)rec->dir_x * FX_INV_256;
        dir_in.y = (f32)rec->dir_y * FX_INV_256;
        dir_in.z = (f32)rec->dir_z * FX_INV_256;
        math_scalar_util_5(mtx, &dir_in, &dir_xf);
        dir_xf.z = 0.0f;
        if (dir_xf.x == dir_xf.z && dir_xf.y == dir_xf.z) {
            return dl;
        }
        vec3_normalize(&dir_xf);
        pos_in.x = 0.0f;
        pos_in.z = 0.0f;
        pos_in.y = -1.0f;
        cos_a = three_component_dot_product(&pos_in, &dir_xf);
        sin_a = sqrtf(1.0f - cos_a * cos_a);
        if (vec2_cross_product(&pos_in, &dir_xf) > 0.0f) {
            sin_a = -sin_a;
        }
    } else {
        f32 angle = 0.0f;
        if (flags & 1) {
            angle += rec->angle_deg * DEG2RAD_F;
        }
        if (flags & F5_LAYER_FLAG_CTR_PIVOT) {
            angle += HALF_PI_F;
        }
        sin_a = math_sin(angle);
        cos_a = __cosf(angle);
    }

    vtx[0].pos_z = (s16)(s32)(pos_xf.z * 256.0f);
    w = rec->width;
    w0 = w * ((f32)rec->pivot_x * FX_INV_256 + 0.5f);
    h = rec->height;
    h0 = h * ((f32)rec->pivot_y * FX_INV_256 + 0.5f);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a - h0 * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[0], &vtx[0]);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a - h0 * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[1], &vtx[0]);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[2], &vtx[0]);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[3], &vtx[0]);

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        DL_CHECK_WM(dl, wm);
    }

    if (rec->flags & F5_TEX_FLAG_POINT_FILT) {
        Gfx *gp = dl++;
        gp->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
        gp->words.dl_arg_word = ((u32)rec->red << 24) | ((u32)rec->green << 16) | ((u32)rec->blue << 8) | (u32)rec->alpha;
    } else {
        Gfx *gp = dl++;
        gp->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
        gp->words.dl_arg_word = F5_RGBA_WHITE;
    }

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        DL_CHECK_WM(dl, wm);
    }

    {
        Gfx *gp = dl++;
        f32 z;
        f32 z_scaled;
        f32 clamped;

        gp->words.dl_cmd_word = G_SETPRIMDEPTH;
        z = pos_xf.z;
        if (coldtbl_ptr.pos_scale_en != 0) {
            z *= 0.03125f;
        }
        if (z < g_dl_cam_near_z) {
            z_scaled = g_dl_cam_near_z * 256.0f;
        } else {
            z_scaled = z * 256.0f;
        }
        z_scaled = (g_dl_persp_z_coef * z_scaled + g_dl_persp_z_bias) / z_scaled;
        clamped = (z_scaled < -1.0f) ? -1.0f : ((z_scaled > 1.0f) ? 1.0f : z_scaled);
        gp->words.dl_arg_word = (u32)((clamped * 511.0f + 511.0f) * 32.0f) << 16;
    }

    {
        InstRec *ir = &((InstRec *)inst_rec_tbl)[((TexMatEntryTexmatCellConsumer *)texmat_table)[rec->texmat_idx].mat_id];
        s32 tex_w = ir->w << 5;
        s32 tex_h = ir->h << 5;
        {
            Gfx *end = dl + 4;
            F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
            DL_CHECK_4(dl, wm, end);
        }
        dl[0].words.dl_cmd_word = F5_G_QUAD_TEX_CMD;
        dl[1].words.dl_cmd_word = 0;
        dl[0].words.dl_arg_word = (((idx[0] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE) << 16) | ((idx[1] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE);
        dl[1].words.dl_arg_word = (((idx[2] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE) << 16) | ((idx[3] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE);
        dl[2].words.dl_cmd_word = 0;
        dl[2].words.dl_arg_word = tex_w << 16;
        dl[3].words.dl_cmd_word = (tex_w << 16) | tex_h;
        dl[3].words.dl_arg_word = tex_h;
        dl += 4;
    }

    return dl;
}

void walk_sprite_rec_chain(HobNode *obj, SpriteChainMtxF *mtx, u8 *pOutFlag2Byte, u8 *pOutFlag3Byte, u8 *pOutFlag4Byte, u8 *pOutFlag5Byte, u16 *pOutMinIdxWord, u16 *pOutMaxIdxWord) {
    StampLink *cursor;
    ColdTblSpriteRec *rec;
    u8 *sb_tags_a;
    u8 *sb_tags_b;

    cursor = stamp_tag_sweep();
    *pOutFlag4Byte = 0;
    *pOutFlag5Byte = 0;
    *pOutFlag2Byte = 0;
    *pOutFlag3Byte = 0;
    *pOutMinIdxWord = 0xFFFF;
    *pOutMaxIdxWord = 0;

    for (rec = ((ColdTblSpriteObj *)obj)->rec_head_u.first_rec; rec != 0; rec = F5_PTR(struct ColdTblSpriteRec, rec->next)) {
        u16 flags = rec->flags;
        s32 idx;
        StampLink *link;
        if ((flags & F5_OBJ_FLAG_COMPACT_VTX) != 0) {
            F5Vec3fPadded v10;
            f32 d;
            u32 count;

            if ((flags & 3) != 0) {
                *pOutFlag5Byte = 1;
            } else {
                *pOutFlag4Byte = 1;
            }
            v10.x = (f32)rec->pos_x * FX_INV_256;
            v10.y = (f32)rec->pos_y * FX_INV_256;
            v10.z = (f32)rec->pos_z * FX_INV_256;
            d = mtx->m[1][2] * v10.x + mtx->m[1][3] * v10.y + mtx->m[2][0] * v10.z + mtx->m[2][3];
            count = coldtbl_ptr.stamp_count;
            idx = (s32)((f32)(s32)d * 256.0f / (32768.0f / (f32)count));
            {
                                s32 clamped;
                if (idx >= 0) {
                    if ((u32)idx >= count) {
                        clamped = count - 1;
                    } else {
                        clamped = idx;
                    }
                } else {
                    clamped = 0;
                }
                idx = clamped;
            }
            if (idx < *pOutMinIdxWord) {
                *pOutMinIdxWord = (u16)idx;
            }
            if ((s32)*pOutMaxIdxWord < idx) {
                *pOutMaxIdxWord = (u16)idx;
            }
            link = cursor++;
            link->rec = (u32)rec;
            sb_tags_a = F5_PTR(u8, stamp_table_heads[1]);
            if (sb_tags_a[idx] == g_dl_stamp_gen_tag) {
                link->next = (u32)F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], idx, StampLink);
            } else {
                link->next = 0;
                sb_tags_a[idx] = g_dl_stamp_gen_tag;
            }
            F5_PTR_IDX_STORE((u32)stamp_table_heads[0], idx, StampLink, link);
        } else {
            if ((flags & 3) != 0) {
                *pOutFlag3Byte = 1;
            } else {
                *pOutFlag2Byte = 1;
            }
            idx = rec->mat_idx;
            if ((((SpriteChainTexMat *)texmat_table)[idx].flags & 1) != 0) {
                idx = ((SpriteChainTexMat *)texmat_table)[idx].mat_id + 1;
            } else {
                idx = 0;
            }
            link = cursor++;
            link->rec = (u32)rec;
            sb_tags_b = (u8 *)((StampBucketTbl *)stamp_table_heads_ptr)->tags;
            if (sb_tags_b[idx] == g_dl_stamp_gen_tag) {
                link->next = (u32)F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), idx, StampLink);
            } else {
                link->next = 0;
                sb_tags_b[idx] = g_dl_stamp_gen_tag;
            }
            F5_PTR_IDX_STORE(F5_PTR_GET(stamp_table_heads_ptr[0], u8), idx, StampLink, link);
        }
    }
}

static __inline__ Gfx *dl_chunk_new_inl(F5_PTR_CELL(void) *end_out) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *head = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_head_ptr_slots[lane];
    if (F5_PTR_LOAD(head, DisplayListChunk) == 0) {
        F5_PTR_STORE(head, DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, lane, F5_PTR_CELL(void)), void);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(end_out, Gfx, &chunk->cmds[31]);
    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, lane, F5_PTR_CELL(void)), void, (void *)chunk);
    return chunk->cmds;
}

void hob_model_dl_emit(u32 pTransform, HobBuilderObj *obj)
{
    HobEmitModel *model;
    u32 obj_flags;
    u32 mode_flags;
    HobTexInstRec *rec;
    Gfx *cur;
    s32 is_mat;
    s32 _lane;
    DisplayListChunk *_chunk;
    u8 memo_b;
    u8 memo_a;
    u32 prev_a;
    u32 prev_b;
    u32 prev_c;
    if (F5_PTR(HobEmitModel, obj->model_u.v)->alpha == 0)
    {
        return;
    }
    obj->last_frame = coldtbl_ptr.frame_counter;
    obj_flags = obj->flags;
    if (obj_flags & 8)
    {
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        obj->flags = obj_flags | F5_OBJ_FLAG_CACHED_DL;
        obj->pool_a_head = (F5Ptr32)0;
        obj->dl_head = (F5Ptr32)0;
        ((F5Ptr32 *)g_dl_lane_head_ptr_slots)[lane] = (F5Ptr32)(u32)&obj->dl_head;
        ((F5Ptr32 *)g_dl_lane_tail_ptr_slots)[lane] = (F5Ptr32)(u32)(&((F5Ptr32 *)dl_renderer_table_second)[lane]);
        ((F5Ptr32 *)dl_lane_a_chunk_head_ptrs)[lane] = (F5Ptr32)(u32)&obj->pool_a_head;
        ((F5Ptr32 *)g_dl_pool_a_lane_tail_ptr_slots)[lane] = (F5Ptr32)(u32)(&((F5Ptr32 *)dl_renderer_table_first)[lane]);
    }
    cur = dl_chunk_new_inl((F5_PTR_CELL(void) *)&dl_capacity_watermark);
    mode_flags = obj->flags | F5_OBJ_FLAG_HOB_MODE_BITS;
    model = F5_PTR(HobEmitModel, obj->model_u.v);
    rec = &((HobTexInstRec *)inst_rec_tbl)[((HobTexMatEntry *)texmat_table)[model->mat_idx].mat_id];
    is_mat = (rec->flags & F5_TEX_FLAG_MIP_OR_ZMODE) != 0;
    child_link_walk(obj, cur, F5_PTR(void, pTransform), is_mat, obj);
    cur = rsp_render_state_block_build(cur, mode_flags, &memo_b, &memo_a);
    if (is_mat != 0)
    {
        cur = material_stamp_pair_emit(cur, model->mat_idx, mode_flags, F5_MAT_EMIT_MODE_STD, &memo_a, 0, &dl_capacity_watermark, 0);
    }
    else
    {
        cur = bucket_dl_emit(cur, model->mat_idx, mode_flags, F5_MAT_EMIT_MODE_STD, &memo_a, &memo_b, 0, &dl_capacity_watermark, 0);
    }
    if (model->u5C.vtx_count != 0)
    {
        {
            if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                {
                    F5_PTR_CELL(Gfx) *_wm_loc;
                    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                    _chunk = dl_chunk_pop();
                    _wm_loc = _wm;
                    if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                    {
                        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                        _chunk->prev = (F5Ptr32)0;
                    }
                    else
                    {
                        DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                        _tail->next = (F5Ptr32)(u32)_chunk;
                        _chunk->prev = (F5Ptr32)(u32)_tail;
                    }
                    _chunk->next = (F5Ptr32)0;
                    F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                    cur = _chunk->cmds;
                }
                ;
            }
        }
        ;
        {
            u32 sz = model->u5C.vtx_count * 16;
            Gfx *_p = cur++;
            u32 n = (sz & F5_RSP_DMA_ALIGN16_MASK) - 1;
            u32 w0;
            if (sz != 0)
            {
                w0 = (n & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_HOB_VTX_BASE;
            }
            else
            {
                w0 = F5_G_DMA_HOB_VTX_BASE;
            }
            _p->words.dl_cmd_word = w0;
            _p->words.dl_arg_word = model->vtx_addr & F5_SEG_ADDR_MASK;
        }
    }
    if (model->u0.flags & 1)
    {
        if (model->u0.flags & 2)
        {
            HobTriNode *node;
            prev_b = 0;
            prev_a = 0;
            prev_c = 0;
            if (model->u0.flags & 8)
            {
                {
                    if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                    {
                        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        {
                            F5_PTR_CELL(Gfx) *_wm_loc;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            _wm_loc = _wm;
                            if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                            {
                                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                            cur = _chunk->cmds;
                        }
                        ;
                    }
                }
                ;
                {
                    Gfx *_p = cur++;
                    _p->words.dl_cmd_word = F5_G_DMA_HOB_AUX_A;
                    _p->words.dl_arg_word = ((u32) model->aux_buf_a) & F5_SEG_ADDR_MASK;
                }
            }
            if (model->u0.flags & F5_HOB_SUB_AUX_B_FLAG)
            {
                {
                    if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                    {
                        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        {
                            F5_PTR_CELL(Gfx) *_wm_loc;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            _wm_loc = _wm;
                            if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                            {
                                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                            cur = _chunk->cmds;
                        }
                        ;
                    }
                }
                ;
                {
                    Gfx *_p = cur++;
                    _p->words.dl_cmd_word = F5_G_DMA_HOB_AUX_B;
                    _p->words.dl_arg_word = ((u32) model->aux_buf_b) & F5_SEG_ADDR_MASK;
                }
            }
            for (node = F5_PTR(HobTriNode, model->tri_list_head); node != 0; node = F5_PTR(HobTriNode, node->next))
            {
                if (node->prim_flags != 0)
                {
                    if (node->tex_seg_a != prev_a)
                    {
                        {
                            if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                            {
                                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                                cur->words.dl_arg_word = 0;
                                {
                                    F5_PTR_CELL(Gfx) *_wm_loc;
                                    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                                    _chunk = dl_chunk_pop();
                                    _wm_loc = _wm;
                                    if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                                    {
                                        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                        _chunk->prev = (F5Ptr32)0;
                                    }
                                    else
                                    {
                                        DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                        _tail->next = (F5Ptr32)(u32)_chunk;
                                        _chunk->prev = (F5Ptr32)(u32)_tail;
                                    }
                                    _chunk->next = (F5Ptr32)0;
                                    F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                                    cur = _chunk->cmds;
                                }
                                ;
                            }
                        }
                        ;
                        {
                            Gfx *_p = cur++;
                            _p->words.dl_cmd_word = F5_G_DMA_NORM_FULL;
                            _p->words.dl_arg_word = node->tex_seg_a & F5_SEG_ADDR_MASK;
                        }
                        prev_a = node->tex_seg_a;
                    }
                    if (node->tex_seg_b != prev_b)
                    {
                        {
                            if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                            {
                                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                                cur->words.dl_arg_word = 0;
                                {
                                    F5_PTR_CELL(Gfx) *_wm_loc;
                                    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                                    _chunk = dl_chunk_pop();
                                    _wm_loc = _wm;
                                    if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                                    {
                                        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                        _chunk->prev = (F5Ptr32)0;
                                    }
                                    else
                                    {
                                        DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                        _tail->next = (F5Ptr32)(u32)_chunk;
                                        _chunk->prev = (F5Ptr32)(u32)_tail;
                                    }
                                    _chunk->next = (F5Ptr32)0;
                                    F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                                    cur = _chunk->cmds;
                                }
                                ;
                            }
                        }
                        ;
                        {
                            Gfx *_p = cur++;
                            _p->words.dl_cmd_word = F5_G_DMA_ATTR_FULL;
                            _p->words.dl_arg_word = node->tex_seg_b & F5_SEG_ADDR_MASK;
                        }
                        prev_b = node->tex_seg_b;
                    }
                    if (node->vtx_seg_addr != prev_c)
                    {
                        {
                            if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                            {
                                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                                cur->words.dl_arg_word = 0;
                                {
                                    F5_PTR_CELL(Gfx) *_wm_loc;
                                    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                                    _chunk = dl_chunk_pop();
                                    _wm_loc = _wm;
                                    if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                                    {
                                        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                        _chunk->prev = (F5Ptr32)0;
                                    }
                                    else
                                    {
                                        DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                        _tail->next = (F5Ptr32)(u32)_chunk;
                                        _chunk->prev = (F5Ptr32)(u32)_tail;
                                    }
                                    _chunk->next = (F5Ptr32)0;
                                    F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                                    cur = _chunk->cmds;
                                }
                                ;
                            }
                        }
                        ;
                        {
                            Gfx *_p = cur++;
                            _p->words.dl_cmd_word = F5_G_DMA_HOB_VTX_FULL;
                            _p->words.dl_arg_word = node->vtx_seg_addr & F5_SEG_ADDR_MASK;
                        }
                        prev_c = node->vtx_seg_addr;
                    }
                    {
                        if ((cur + 2) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                        {
                            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                            cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                            cur->words.dl_arg_word = 0;
                            {
                                F5_PTR_CELL(Gfx) *_wm_loc;
                                _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                                _chunk = dl_chunk_pop();
                                _wm_loc = _wm;
                                if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                                {
                                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                    _chunk->prev = (F5Ptr32)0;
                                }
                                else
                                {
                                    DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                    _tail->next = (F5Ptr32)(u32)_chunk;
                                    _chunk->prev = (F5Ptr32)(u32)_tail;
                                }
                                _chunk->next = (F5Ptr32)0;
                                F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                                cur = _chunk->cmds;
                            }
                            ;
                        }
                    }
                    ;
                    {
                        cur[0].words.dl_cmd_word = (((u32) (model->z_scale * 4096.0f)) & F5_U16_MASK_U) | F5_G_TRI_BATCH;
                        cur[0].words.dl_arg_word = ((node->vtx_seg_addr & F5_SEG_ADDR_MASK) << 8) | F5_HOB_BATCH_TAG_MESH;
                        cur[1].words.dl_cmd_word = (u32) node->tri_data;
                        cur[1].words.dl_arg_word = (u32) node;
                        cur[2].words.dl_cmd_word = (model->tri_param_a << 16) | model->tri_param_b;
                        cur[2].words.dl_arg_word = (model->tri_param_c << 16) | model->u0.h.tri_param;
                        cur += 3;
                    }
                }
            }

        }
        {
            HobTriNode *node;
            {
                {
                    if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                    {
                        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        {
                            F5_PTR_CELL(Gfx) *_wm_loc;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            _wm_loc = _wm;
                            if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                            {
                                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                            cur = _chunk->cmds;
                        }
                        ;
                    }
                }
                ;
                {
                    u32 sz = model->norm_count * 4;
                    Gfx *_p = cur++;
                    u32 n = ((sz + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                    u32 w0;
                    if (sz != 0)
                    {
                        w0 = (n & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_NORM_BASE;
                    }
                    else
                    {
                        w0 = F5_G_DMA_NORM_BASE;
                    }
                    _p->words.dl_cmd_word = w0;
                    _p->words.dl_arg_word = model->norm_addr & F5_SEG_ADDR_MASK;
                }
            }
            {
                {
                    if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                    {
                        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        {
                            F5_PTR_CELL(Gfx) *_wm_loc;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            _wm_loc = _wm;
                            if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                            {
                                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                            cur = _chunk->cmds;
                        }
                        ;
                    }
                }
                ;
                {
                    u32 sz = model->attr_count * 4;
                    Gfx *_p = cur++;
                    u32 n = ((sz + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                    u32 w0;
                    if (sz != 0)
                    {
                        w0 = (n & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_ATTR_BASE;
                    }
                    else
                    {
                        w0 = F5_G_DMA_ATTR_BASE;
                    }
                    _p->words.dl_cmd_word = w0;
                    _p->words.dl_arg_word = model->attr_addr & F5_SEG_ADDR_MASK;
                }
            }
            for (node = F5_PTR(HobTriNode, model->tri_list_head); node != 0; node = F5_PTR(HobTriNode, node->next))
            {
                if (node->prim_flags != 0)
                {
                    if ((cur + 5) > F5_PTR_GET(dl_capacity_watermark, Gfx))
                    {
                        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        {
                            F5_PTR_CELL(Gfx) *_wm_loc;
                            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                            _chunk = dl_chunk_pop();
                            _wm_loc = _wm;
                            if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                            {
                                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                                _chunk->prev = (F5Ptr32)0;
                            }
                            else
                            {
                                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                                _tail->next = (F5Ptr32)(u32)_chunk;
                                _chunk->prev = (F5Ptr32)(u32)_tail;
                            }
                            _chunk->next = (F5Ptr32)0;
                            F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                            cur = _chunk->cmds;
                        }
                        ;
                    }
                    {
                        cur[0].words.dl_cmd_word = (((u32) (model->offset_x * 256.0f)) & F5_U16_MASK_U) | F5_G_TRI_BATCH_EX;
                        cur[0].words.dl_arg_word = (((u32) (model->offset_y * 256.0f)) << 16) | F5_HOB_BATCH_TAG_SPRITE;
                        cur[1].words.dl_cmd_word = (u32) node->tri_data;
                        cur[1].words.dl_arg_word = (((model->red << 24) | (model->green << 16)) | (model->blue << 8)) | model->alpha;
                        cur[2].words.dl_cmd_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_int << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_int;
                        cur[2].words.dl_arg_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_frac << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_frac;
                        cur[3].words.dl_cmd_word = (rec->width << 21) | (rec->height << 5);
                        cur[3].words.dl_arg_word = (((u32) (model->scale_x * 256.0f)) << 16) | (((u32) (model->scale_y * 256.0f)) & F5_U16_MASK_U);
                        cur[4].words.dl_cmd_word = node->prim_flags;
                        cur[4].words.dl_arg_word = model->u5C.b.vtx_count_byte;
                        cur += 5;
                    }
                }
            }

        }
    }
    else
    {
        {
            {
                if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                {
                    F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    {
                        F5_PTR_CELL(Gfx) *_wm_loc;
                        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                        _chunk = dl_chunk_pop();
                        _wm_loc = _wm;
                        if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                        {
                            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                            _chunk->prev = (F5Ptr32)0;
                        }
                        else
                        {
                            DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                            _tail->next = (F5Ptr32)(u32)_chunk;
                            _chunk->prev = (F5Ptr32)(u32)_tail;
                        }
                        _chunk->next = (F5Ptr32)0;
                        F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                        cur = _chunk->cmds;
                    }
                    ;
                }
            }
            ;
            {
                u32 sz = model->norm_count * 4;
                Gfx *_p = cur++;
                u32 n = ((sz + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                u32 w0;
                if (sz != 0)
                {
                    w0 = (n & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_NORM_BASE;
                }
                else
                {
                    w0 = F5_G_DMA_NORM_BASE;
                }
                _p->words.dl_cmd_word = w0;
                _p->words.dl_arg_word = model->norm_addr & F5_SEG_ADDR_MASK;
            }
        }
        {
            {
                if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                {
                    F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    {
                        F5_PTR_CELL(Gfx) *_wm_loc;
                        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                        _chunk = dl_chunk_pop();
                        _wm_loc = _wm;
                        if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                        {
                            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                            _chunk->prev = (F5Ptr32)0;
                        }
                        else
                        {
                            DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                            _tail->next = (F5Ptr32)(u32)_chunk;
                            _chunk->prev = (F5Ptr32)(u32)_tail;
                        }
                        _chunk->next = (F5Ptr32)0;
                        F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                        cur = _chunk->cmds;
                    }
                    ;
                }
            }
            ;
            {
                u32 sz = model->attr_count * 4;
                Gfx *_p = cur++;
                u32 n = ((sz + 7) & F5_RSP_DMA_ALIGN8_MASK) - 1;
                u32 w0;
                if (sz != 0)
                {
                    w0 = (n & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_ATTR_BASE;
                }
                else
                {
                    w0 = F5_G_DMA_ATTR_BASE;
                }
                _p->words.dl_cmd_word = w0;
                _p->words.dl_arg_word = model->attr_addr & F5_SEG_ADDR_MASK;
            }
        }
        if (F5_PTR_GET(dl_capacity_watermark, Gfx) < (cur + 5))
        {
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            cur->words.dl_arg_word = 0;
            {
                F5_PTR_CELL(Gfx) *_wm_loc;
                _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                _chunk = dl_chunk_pop();
                _wm_loc = _wm;
                if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                {
                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                }
                else
                {
                    DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                }
                _chunk->next = (F5Ptr32)0;
                F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                cur = _chunk->cmds;
            }
            ;
        }
        {
            cur[0].words.dl_cmd_word = ((((model->batch_count_bits >> 5) & F5_U8_MASK_U) << 16) | F5_G_TRI_BATCH) | (((u32) (model->offset_x * 256.0f)) & F5_U16_MASK_U);
            cur[0].words.dl_arg_word = (((u32) (model->offset_y * 256.0f)) << 16) | F5_HOB_BATCH_TAG_SPRITE;
            cur[1].words.dl_cmd_word = obj->moveword_arg;
            cur[1].words.dl_arg_word = (((model->red << 24) | (model->green << 16)) | (model->blue << 8)) | model->alpha;
            cur[2].words.dl_cmd_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_int << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_int;
            cur[2].words.dl_arg_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_frac << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_frac;
            cur[3].words.dl_cmd_word = (rec->width << 21) | (rec->height << 5);
            cur[3].words.dl_arg_word = (((u32) (model->scale_x * 256.0f)) << 16) | (((u32) (model->scale_y * 256.0f)) & F5_U16_MASK_U);
            cur[4].words.dl_cmd_word = INVALID_HANDLE_U32;
            cur[4].words.dl_arg_word = model->u5C.b.vtx_count_byte;
            cur += 5;
        }
    }
    {
        if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            cur->words.dl_arg_word = 0;
            {
                F5_PTR_CELL(Gfx) *_wm_loc;
                _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                _chunk = dl_chunk_pop();
                _wm_loc = _wm;
                if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                {
                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                }
                else
                {
                    DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                }
                _chunk->next = (F5Ptr32)0;
                F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                cur = _chunk->cmds;
            }
            ;
        }
    }
    ;
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = G_RDPPIPESYNC;
        _p->words.dl_arg_word = 0;
    }
    cur->words.dl_cmd_word = G_ENDDL;
    cur->words.dl_arg_word = 0;
    dl_parity_buffer_set_activate();
}

static __inline__ Gfx *dl_alloc_chunk(F5_PTR_CELL(Gfx) *wm) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *tail_slot;
    if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == NULL) {
        F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    tail_slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[lane];
    chunk->next = (F5Ptr32)0;
    ((GfxPtrU_anb *)wm)->p = (F5Ptr32)(u32)&chunk->cmds[31];
    ((DlChunkPtrU_anb *)tail_slot)->p = (F5Ptr32)(u32)chunk;
    return chunk->cmds;
}

static __inline__ void actor_vtx_flush(void) {
    u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
    u32 masked = (span_bytes & F5_RSP_DMA_ALIGN8_MASK) - 1;
    Gfx *p = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
    u32 w0;
    if (span_bytes != 0) {
        w0 = (masked & F5_RSP_DMA_LEN_MASK) | F5_G_DMA_VTX_BASE;
    } else {
        w0 = F5_G_DMA_VTX_BASE;
    }
    p->words.dl_cmd_word = w0;
    p->words.dl_arg_word = ((u32)dl_cmd_cursor_b_pp.vtx_count << 24) | ((u32)dl_cmd_cursor_b_pp.vtx_base & F5_SEG_ADDR_MASK);
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}

static __inline__ Gfx *actor_vtx_push(Gfx *dl, u16 *out_idx, Vtx8 *src) {
    if (F5_RSP_VTX_BATCH_CAP - dl_cmd_cursor_b_pp.vtx_count <= 0) {
        actor_vtx_flush();
        dl = dl_group_open_both_ctx(dl);
    }
    ((Vtx8 *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base))[dl_cmd_cursor_b_pp.vtx_count] = *src;
    *out_idx = dl_cmd_cursor_b_pp.vtx_count++;
    return dl;
}

void actor_node_builder(void *walkCtxPtr, HobNode *pActorNode) {
    u16 vtx_idx[32];
    Vtx8 vtx_buf[8];
    u8 memoB;
    u8 memoA;
    Gfx *dl;
    SpriteDesc *desc;
    InstRec *inst;
    s32 is_alpha;
    f32 half_w;
    f32 half_h;
    s32 tw;
    s32 th;

    pActorNode->frame_id = coldtbl_ptr.frame_counter;
    if (pActorNode->flags & 8) {
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        pActorNode->flags |= F5_OBJ_FLAG_CACHED_DL;
        pActorNode->xlu_chunk_head = NULL;
        pActorNode->opaque_chunk_head = NULL;
        g_dl_lane_head_ptr_slots[lane] = (u32)&pActorNode->opaque_chunk_head;
        g_dl_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_second[lane]);
        dl_lane_a_chunk_head_ptrs[lane] = (u32)&pActorNode->xlu_chunk_head;
        g_dl_pool_a_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_first[lane]);
    }

    dl = dl_alloc_chunk(&dl_capacity_watermark);
    desc = ((SpriteDesc *)pActorNode->desc);
    inst = &((InstRec *)inst_rec_tbl)[((TexMatEntryActorNodeBuilder *)texmat_table)[desc->mat_idx].inst_idx];
    is_alpha = (inst->flags & F5_TEX_FLAG_MIP_OR_ZMODE) != 0;
    child_link_walk(pActorNode, dl, walkCtxPtr, is_alpha, pActorNode);
    dl = rsp_render_state_block_build(dl, pActorNode->flags, &memoB, &memoA);
    if (is_alpha != 0) {
        dl = material_stamp_pair_emit(dl, desc->mat_idx, pActorNode->flags, F5_MAT_EMIT_MODE_STD, &memoA, 0, &dl_capacity_watermark, 0);
    } else {
        dl = bucket_dl_emit(dl, desc->mat_idx, pActorNode->flags, F5_MAT_EMIT_MODE_STD, &memoA, &memoB, 0, &dl_capacity_watermark, 0);
    }

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    {
        Gfx *p = dl++;
        p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
        p->words.dl_arg_word = F5_G_CLR_CULL_BACK;
    }

    half_w = desc->width * 0.5f * 256.0f;
    half_h = desc->height * 0.5f * 256.0f;
    vtx_buf[0].pos_y = 0;
    dl = dl_group_open_both_ctx(dl);

    vtx_buf[0].pos_z = (s16)(s32)half_h;
    vtx_buf[0].pos_x = (s16)(s32)-half_w;
    dl = actor_vtx_push(dl, &vtx_idx[0], &vtx_buf[0]);

    vtx_buf[0].pos_x = (s16)(s32)half_w;
    vtx_buf[0].pos_z = (s16)(s32)half_h;
    dl = actor_vtx_push(dl, &vtx_idx[1], &vtx_buf[0]);

    vtx_buf[0].pos_x = (s16)(s32)half_w;
    vtx_buf[0].pos_z = (s16)(s32)-half_h;
    dl = actor_vtx_push(dl, &vtx_idx[2], &vtx_buf[0]);

    vtx_buf[0].pos_x = (s16)(s32)-half_w;
    vtx_buf[0].pos_z = (s16)(s32)-half_h;
    dl = actor_vtx_push(dl, &vtx_idx[3], &vtx_buf[0]);

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    {
        Gfx *p = dl++;
        p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
        p->words.dl_arg_word = ((u32)desc->r << 24) | ((u32)desc->g << 16) | ((u32)desc->b << 8) | desc->a;
    }

    tw = inst->w << 5;
    th = inst->h << 5;
    if (dl + 4 > F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    dl[0].words.dl_cmd_word = F5_G_QUAD_TEX_CMD;
    dl[1].words.dl_cmd_word = 0;
    dl[0].words.dl_arg_word = (((vtx_idx[0] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE) << 16) | ((vtx_idx[1] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE);
    dl[1].words.dl_arg_word = (((vtx_idx[2] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE) << 16) | ((vtx_idx[3] * F5_RSP_VTX_STRIDE) + F5_RSP_VTX_DMEM_BASE);
    dl[2].words.dl_cmd_word = F5_GBI_CMD(G_SETCIMG, 0xF0FFF0U);
    dl[2].words.dl_arg_word = ((tw - 0x10) << 16) | 0xFFF0U;
    dl[3].words.dl_cmd_word = ((tw - 0x10) << 16) | ((th - 0x10) & F5_U16_MASK_U);
    dl[3].words.dl_arg_word = F5_GBI_CMD(G_SETCIMG, 0xF00000U) | ((th - 0x10) & F5_U16_MASK_U);
    dl += 4;

    actor_vtx_flush();

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    {
        Gfx *p = dl++;
        p->words.dl_cmd_word = G_RDPPIPESYNC;
        p->words.dl_arg_word = 0;
    }
    dl->words.dl_cmd_word = G_ENDDL;
    dl->words.dl_arg_word = 0;
    dl_parity_buffer_set_activate();
}

s32 coldtbl_init_caller(s16 widthWord, s16 heightWord, s16 heightExtraAWord, s16 heightExtraBWord, s32 extraWord, ArenaNode *pArenaNodes, u32 arenaBytes, s32 *pStreamPairArr, s32 texelBaseWord, s32 palDeltaBytes, s32 fbBaseWord, s32 fbOffsetWord, u32 flagsWord, u16 texMatCountWord, u16 texChanIdWord, u16 texHashBytes, u16 emitStatCountWord, u16 xformCountWord, s32 initArgWord)
{
        extern void *heap_alloc(u32, u16);

    TexRelayArg relay;
    u32 i;
    ArenaNode *cur;
    ArenaNode *prev;
    ArenaNode *end;
    float defaultF38Float;
    u32 uk;
    s32 sk;
    void *xform_tmp;
    osCreateMesgQueue(((u8 *)(&resource_mgr_port)), resource_mgr_msgq_buf, 1);
    osSendMesg(((u8 *)(&resource_mgr_port)), 0, 0);
    dl_mutex_recursion_count = 0;
    dl_mutex_owner_tcb_w = 0;
    coldtbl_ptr.w = widthWord;
    coldtbl_ptr.h = heightWord;
    coldtbl_ptr.owner_thread = 0;
    coldtbl_ptr.full_h = (heightWord + heightExtraAWord) + heightExtraBWord;
    if (!(flagsWord & F5_INIT_FLAG_NO_ALT_MODE))
    {
        coldtbl_ptr.seg_base = extraWord;
    }
    else
    {
        coldtbl_ptr.seg_base = 0;
    }
    coldtbl_ptr.default_othermode_state = coldtbl_ptr.othermode_state = (flagsWord & 1) ? (1) : ((flagsWord & 2) ? (2) : (0));
    coldtbl_ptr.fb_slot_sel = (flagsWord >> 2) & 1;
    coldtbl_ptr.status_mask_sel_d = (flagsWord >> 5) & 1;
    coldtbl_ptr.status_mask_sel_b = (flagsWord >> 3) & 1;
    coldtbl_ptr.status_mask_sel_c = (flagsWord >> 4) & 1;
    coldtbl_ptr.interlace_flag = (flagsWord >> 6) & 1;
    coldtbl_ptr.dup_fb_flag = (flagsWord >> 7) & 1;
    coldtbl_ptr.mode_code_u8 = (flagsWord >> 8) & 1;
    coldtbl_ptr.texel_base = texelBaseWord;
    coldtbl_ptr.pal_base = texelBaseWord + palDeltaBytes;
    coldtbl_ptr.aspect = 1.3333334f;
    coldtbl_ptr.othermode_def_a = 0x40;
    coldtbl_ptr.othermode_def_b = 0;
    coldtbl_ptr.init_state = 0;
    coldtbl_ptr.alt_othermode_en = 0;
    coldtbl_ptr.tex_rec_seq = 0;
    rect_supply_tbl_pp = 0;
    coldtbl_ptr.texmat_count = texMatCountWord;
    texmat_table = (u32)(heap_alloc(coldtbl_ptr.texmat_count * 0x14, 0));
    mem_zero_dcache( (void *)texmat_table, coldtbl_ptr.texmat_count * 0x14);
    relay.flags &= ~1;
    {
        static const TexChan default_ch = { { F5_BE_BYTES32(0x6d61745fU), F5_BE_BYTES32(0x64656661U), F5_BE_BYTES32(0x756c7400U) } };
        relay.ch = default_ch;
    }
    tex_desc_relay(&relay, 0);
    coldtbl_ptr.stamp_count = coldtbl_ptr.texmat_count + 1;
    coldtbl_ptr.stamp_sweep_count = (coldtbl_ptr.stamp_count / 0xFFU) + 2;
    F5_PTR_IDX_STORE(stamp_table_heads_ptr, 0, u8, (u8 *)heap_alloc(coldtbl_ptr.stamp_count * 4, 0));
    F5_PTR_IDX_STORE(stamp_table_heads_ptr, 1, u8, (u8 *)heap_alloc(coldtbl_ptr.stamp_count, 0));
    stamp_table_heads[0] = (u32)heap_alloc(coldtbl_ptr.stamp_count * 4, 0);
    stamp_table_heads[1] = (u32)heap_alloc(coldtbl_ptr.stamp_count, 0);
    xform_tmp = heap_alloc(xformCountWord * F5_XFORM_REC_STRIDE, 0);
    coldtbl_ptr.dl_parity = 0;
    defaultF38Float = 400.0f;
    coldtbl_ptr.xform_count = xformCountWord;
    F5_PTR_STORE(&xform_rec_array_base_pp, void, xform_tmp);
    {
        s32 streamPair0 = pStreamPairArr[0];
        s32 streamPair1 = pStreamPairArr[1];
        coldtbl_ptr.fill_r = 0;
        coldtbl_ptr.fill_g = 0;
        coldtbl_ptr.fill_b = 0;
        coldtbl_ptr.pass_cmd_en = 1;
        coldtbl_ptr.do_pass0 = ((flagsWord >> 9) ^ 1) & 1;
        coldtbl_ptr.do_pass1 = 1;
        ushort_tbl_p = 0;
        coldtbl_ptr.u78_view.words.stream_pair_0 = streamPair0;
        coldtbl_ptr.u78_view.words.stream_pair_1 = streamPair1;
    }
    dl_color_bytes_store(F5_RGBA_ALPHA_OPAQUE, F5_RGBA_ALPHA_OPAQUE, F5_RGBA_ALPHA_OPAQUE);
    coldtbl_ptr.grad_start = defaultF38Float;
    coldtbl_ptr.rsp_done_msg_pending = 0;
    coldtbl_ptr.rsp_task_active = coldtbl_ptr.rsp_done_msg_pending;
    coldtbl_ptr.park_msg_pending = coldtbl_ptr.rsp_task_active;
    vi_latch_cfg_entries[10] = fbBaseWord;
    coldtbl_ptr.grad_end = 720.0f;
    vi_latch_cfg_entries[11] = (fbBaseWord - 0x10) + ((unsigned long long) fbOffsetWord);
    g_dl_stamp_gen_tag = 1;
    coldtbl_ptr.park_msg_flag = coldtbl_ptr.park_msg_pending;
    coldtbl_ptr.rsp_task_state = 0;
    for (i = 0; i < coldtbl_ptr.stamp_count; i++)
    {
        F5_PTR(u8, stamp_table_heads_ptr[1])[i] = 0;
    }

    for (i = 0; i < coldtbl_ptr.stamp_count; i++)
    {
        F5_PTR(u8, stamp_table_heads[1])[i] = 0;
    }

    stamp_tag_cursor_b = 0;
    stamp_tag_cursor_a = 0;
    coldtbl_init(texChanIdWord, texChanIdWord, initArgWord);
    cur = pArenaNodes;
    prev = 0;
    end = cur + (arenaBytes / sizeof(ArenaNode));
    dl_free_chunk_count_w = 0;
    for (; cur < end; cur++)
    {
        cur->prev =(u32)( prev);
        prev = cur;
        dl_free_chunk_count_w++;
        cur->next =(u32)( cur + 1);
    }
    cur[-1].next = 0;
    F5_PTR_STORE((&dl_arena_freelist_pp), ArenaNode, pArenaNodes);
    for (uk = 0; uk < 2; uk++)
    {
        dl_parity_pool_b_head_ptrs[uk] = 0;
        dl_parity_pool_a_head_ptrs[uk] = 0;
        g_dl_parity_chunk_heads[uk] = 0;
    }

    inflight_rec_list_tail_pp = 0;
    inflight_rec_list_head_pp = 0;
    coldtbl_ptr.frame_counter = 1;
    emit_base_statics_ptr_w = (u32)heap_alloc(emitStatCountWord << 3, 0);
    g_dl_emit_stat_count = emitStatCountWord;
    tex_hash_tbl_pp = (u32)heap_alloc((unsigned long) texHashBytes, 0);
    mem_zero_dcache((void *)tex_hash_tbl_pp, tex_hash_table_byte_size);
    tex_hash_table_byte_size = texHashBytes;
    for (sk = 31; sk >= 0; sk--)
    {
        dl_vertex_slot_hash_hash_entries[sk].gen = 0;
    }

    vtx_cache_gen_w = 1;
    g_dl_vtx_hash_gc_cursor = 0;
    g_vi_prev_timestamp.prev = -1;
    g_vi_prev_timestamp.delta = 0;
    g_profiler_rdp_enabled = 0;
    coldtbl_ptr.dc0_retry_flag = 0;
    ushort_tbl_p = 0;
    /* PC_PORT: Expand alpha-pass child matrix buffers from 0x800 (32 matrices) to
     * 0x4000 (256 matrices) so dense widescreen scenes never overflow the heap buffer. */
    g_dl_child_link_bufs[0] = (u32)heap_alloc(0x4000, 0);
    g_dl_child_link_bufs[1] = (u32)heap_alloc(0x4000, 0);
    return 1;
}

Gfx *dl_chunk_new(F5_PTR_CELL(Gfx) *end_out) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *head = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_head_ptr_slots[lane];
    if (F5_PTR_LOAD(head, DisplayListChunk) == 0) {
        F5_PTR_STORE(head, DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
    F5_PTR_STORE(end_out, Gfx, &chunk->cmds[31]);
    return chunk->cmds;
}

void dl_chunk_chain_append(DlChunkChain *chain) {
    DisplayListChunk *chunk = dl_chunk_pop();
    if (F5_PTR_GET(chain->head, DisplayListChunk) == NULL) {
        F5_PTR_SET(chain->head, DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_GET(chain->tail, DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    F5_PTR_SET(chain->tail, DisplayListChunk, chunk);
    F5_PTR_SET(chain->cur, Gfx, chunk->cmds);
    chunk->next = (F5Ptr32)0;
}

void dl_chunk_chain_splice(DlChunkChain *chain) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    F5_PTR_CELL(DisplayListChunk) *head = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_head_ptr_slots[lane];
    DisplayListChunk *chunk = F5_PTR_GET(chain->head, DisplayListChunk);
    if (F5_PTR_LOAD(head, DisplayListChunk) == 0) {
        F5_PTR_STORE(head, DisplayListChunk, chunk);
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, F5_PTR_GET(chain->tail, DisplayListChunk));
}

void vi_mode_apply_with_coldtbl(
    s16 width, s16 height, u16 vTop, u16 vBot,
    s32 fbPtrs, s32 segBase, s32 arenaNodes, s32 arenaBytes,
    s32 streamPairArr, s32 texelBase, s32 palDeltaBytes, s32 fbBase,
    s32 fbOffset, u32 modeFlags, u8 fieldOffset,
    u16 texMatCount, u16 texChanId, u16 texHashBytes, u16 emitStatCount, u16 xformCount, s32 coldtblNodeCount) {
    extern void * heap_alloc(u32, u16);

    u8 cbliftEn;
    g_dl_viewport.vp.vtrans[2] = F5_VP_DEPTH_HALF_MAX;
    g_dl_viewport.vp.vscale[2] = F5_VP_DEPTH_HALF_MAX;
    mix_tweak_word_pair_zero();
    cbliftEn = (modeFlags >> 12) & 1;
    coldtbl_ptr.sealed_frame_pending = 0;
    coldtbl_ptr.cblift_mode = cbliftEn;
    coldtbl_ptr.pos_scale_en = cbliftEn;
    vi_mode_record_setup(
        width, height, (u16)vTop, (u16)vBot,
        (modeFlags >> 2) & 1, (modeFlags >> 3) & 1, (modeFlags >> 4) & 1,
        (modeFlags >> 5) & 1, (modeFlags >> 6) & 1, (modeFlags >> 7) & 1,
        (modeFlags >> 8) & 1, F5_PTR(void, fbPtrs), fieldOffset, 0);
    coldtbl_init_caller(
        width, height, (s16)vTop, (s16)vBot,
        segBase, F5_PTR(void, arenaNodes), arenaBytes, F5_PTR(void, streamPairArr), texelBase, palDeltaBytes, fbBase, fbOffset, modeFlags,
        texMatCount, texChanId, texHashBytes, emitStatCount, xformCount, coldtblNodeCount);
    g_vi_coldtbl_work_buf_ptr = heap_alloc(0x1280, 0x80);
}

void vi_mode_reinit_with_coldtbl(
    s16 width, s16 height, u16 vTop, u16 vBot,
    s32 fbPtrs, s32 segBase, s32 arenaNodes, s32 arenaBytes,
    s32 streamPairArr, s32 texelBase, s32 palDeltaBytes, s32 fbBase,
    s32 fbOffset, u32 modeFlags, u8 fieldOffset,
    u16 texMatCount, u16 texChanId, u16 texHashBytes, u16 emitStatCount, u16 xformCount, s32 coldtblNodeCount) {
    u8 cbliftEn;
    present_barrier_and_frame_record_drain();
    fb_display_mode_reinit_cycle();
    dc0_lock_round();
    mix_tweak_word_pair_zero();
    cbliftEn = (modeFlags >> 12) & 1;
    coldtbl_ptr.sealed_frame_pending = 0;
    coldtbl_ptr.cblift_mode = cbliftEn;
    coldtbl_ptr.pos_scale_en = cbliftEn;
    vi_mode_record_setup(
        width, height, (u16)vTop, (u16)vBot,
        (modeFlags >> 2) & 1, (modeFlags >> 3) & 1, (modeFlags >> 4) & 1,
        (modeFlags >> 5) & 1, (modeFlags >> 6) & 1, (modeFlags >> 7) & 1,
        (modeFlags >> 8) & 1, F5_PTR(void, fbPtrs), fieldOffset, 1);
    coldtbl_init_caller(
        width, height, (s16)vTop, (s16)vBot,
        segBase, F5_PTR(void, arenaNodes), arenaBytes, F5_PTR(void, streamPairArr), texelBase, palDeltaBytes, fbBase, fbOffset, modeFlags,
        texMatCount, texChanId, texHashBytes, emitStatCount, xformCount, coldtblNodeCount);
    debug_font_init();
}

void dc0_retry_wait(void) {
    while (coldtbl_ptr.sealed_frame_pending != 0) {
        dc0_lock_round();
    }
    coldtbl_ptr.dc0_retry_flag = 1;
    heap_tertiary_region_ptr_zero();
}

void tertiary_heap_gate_flag_set_one(void)

{
  g_heap_tertiary_inhibit_flag = 1;
  return;
}

void frame_counter_reset(void)

{
  dl_frame_consume();
  dl_segment_count = 0;
  stamp_index = 0;
  g_dl_renderer_table_cursor = 0;
  child_link_frame_count = 0;
  frame_seg_counter = 0;
  mem_zero_dcache(g_dl_seg_buckets, F5_SEG_BUCKETS_INIT_SIZE);
  return;
}

void node_pending_pair_clear(HobNode *node)
{
    node->u2c.state_word = F5_PACK_BE_U16_PAIR(0, INVALID_IDX_U16);
    node->frame_id = 0;
    return;
}

void record_emit_driver(s32 emitRecordPtrWord) {
    u8 mtx_buf[64];

    g_dl_prim_depth_word = F5_DEFAULT_PRIM_DEPTH;
    F5_PTR(EmitRecordFlagsView, emitRecordPtrWord)->render_flags = (s32) ((F5_PTR(EmitRecordFlagsView, emitRecordPtrWord)->render_flags | 8) & ~F5_OBJ_FLAG_CACHED_DL);
    matrix_identity_init((s32) mtx_buf);
    tile_stream_emit(mtx_buf, F5_PTR(void, emitRecordPtrWord), 0U, 0);
}

void dl_color_store_and_coldtbl_gradient_set(s32 redByte, s32 greenByte, s32 blueByte, f32 gradStart, f32 gradSpanDivisor) {
    dl_color_bytes_store(redByte & F5_U8_MASK, greenByte & F5_U8_MASK, blueByte & F5_U8_MASK);
    {
        ColdTblState *pState = &coldtbl_ptr;
        pState->grad_start = gradStart;
    }
    {
        ColdTblState *pState = &coldtbl_ptr;
        pState->grad_end = (f32) (((32.0f) / gradSpanDivisor) + gradStart);
    }
}

void coldtbl_gradient_range_set(f32 gradientStartF, f32 gradientEndF) {
    (((ColdTblState *)&coldtbl_ptr)->grad_start) = gradientStartF;
    (((ColdTblState *)&coldtbl_ptr)->grad_end) = gradientEndF;
}

void dl_color_bytes_store(u8 red, u8 green, u8 blue) {
    coldtbl_ptr.color_rgb[0] = red;
    coldtbl_ptr.color_rgb[1] = green;
    coldtbl_ptr.color_rgb[2] = blue;
}

void tex_alt_state_flag_set(u8 alt_state_byte)

{
  g_coldtbl_tex_state_alt_flag = alt_state_byte;
  return;
}

void color_rgb_bytes_store(s8 fillR, s8 fillG, s8 fillB) {
    coldtbl_ptr.fill_r = fillR;
    coldtbl_ptr.fill_g = fillG;
    coldtbl_ptr.fill_b = fillB;
}

void dl_clear_pass_enable_set(u8 stored_byte)

{
  g_coldtbl_clear_pass_en = stored_byte;
  return;
}

void dl_append_rect_arg_b_set(u8 stored_byte)

{
  dl_append_rect_arg_b = stored_byte;
  return;
}

void dl_append_rect_arg_a_set(u8 stored_byte)

{
  dl_append_rect_arg_a = stored_byte;
  return;
}

void dl_ushort_table_ptr_set(u32 ushort_table_addr)

{
  ushort_tbl_p = ushort_table_addr;
  return;
}

void canvas_scale_word_store(u32 stored_word)

{
  rect_supply_tbl_pp = stored_word;
  return;
}

void render_state_operand_a_select_from_table(s32 operandSelIdx) {
    render_state_cmd_operand_a = (((s32 *)render_state_operand_sel_tbl_a))[operandSelIdx & F5_U8_MASK];
}

void render_state_operand_b_select_from_table(s32 operandSelIdx) {
    render_state_cmd_operand_b = (((s32 *)render_state_operand_sel_tbl_b))[operandSelIdx & F5_U8_MASK];
}

void sample_frame_time_ratios(f32 *outRatiosFloatPtr) {
    f32 v;
    vi_mutex_acquire();
    outRatiosFloatPtr[0] = vi_time_ratio_sample() * 0.001f;
    if (coldtbl_ptr.sealed_frame_pending != 0) {
        v = vi_count_timing_ratio_delta();
    } else {
        v = (f32)g_vi_frame_delta_ticks / (f32)g_vi_ticks_per_frame;
    }
    outRatiosFloatPtr[1] = v;
    sync_release_pair_post_b();
}

s32 audio_callback_slot_claim(s32 val) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (coldtbl_ptr.u64_view.slot_vals[i] == 0) {
            coldtbl_ptr.u64_view.slot_vals[i] = val;
            return 1;
        }
    }
    return 0;
}

void coldtbl_f64_slots_zero_first_match(s32 slotValueToClear) {
    s32 slotIdx;
    for (slotIdx = 0; slotIdx < 2; slotIdx++) {
        if (coldtbl_ptr.u64_view.slot_vals[slotIdx] == slotValueToClear) {
            coldtbl_ptr.u64_view.slot_vals[slotIdx] = 0;
            break;
        }
    }
}

int coldtbl_record_bytes_total(void)

{
  return dl_free_chunk_count_w * 0x108;
}

void logo_float_table_fill(f32 *floatTablePtr, F5_RET_ABI(f32, s32) roleValue) {
    g_dl_tex_coord_scale = roleValue;
    g_dl_rsp_param_vec3_s16[0] = (s16) (s32) (floatTablePtr[0] * 256.0f);
    g_dl_rsp_param_vec3_s16[1] = (s16) (s32) (floatTablePtr[1] * 256.0f);
    g_dl_rsp_param_vec3_s16[2] = (s16) (s32) (floatTablePtr[2] * 256.0f);
}

void coldtbl_sync_acquire_gate(void)

{
  if ((dl_mutex_owner_tcb_w != F5_RUNNING_THREAD()) ||
     (dl_mutex_recursion_count = dl_mutex_recursion_count + 1, dl_mutex_recursion_count == 1)) {
    osRecvMesg(((s32)&resource_mgr_port),0,1);
    dl_mutex_recursion_count = 1;
    dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
  }
  return;
}

void coldtbl_sync_release_gate(void) {
    if ((dl_mutex_owner_tcb_w != F5_RUNNING_THREAD()) || (--dl_mutex_recursion_count == 0)) {
        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
        dl_mutex_owner_tcb_w = 0;
        __sync_synchronize();
        osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);
    }
}

void frame_time_delta_latch(void) {
    if (g_vi_prev_timestamp.prev == -1) {
        g_vi_prev_timestamp.delta = 0;
    } else {
        g_vi_prev_timestamp.delta = g_vi_retrace_timestamp - g_vi_prev_timestamp.prev;
    }
    g_vi_prev_timestamp.prev = g_vi_retrace_timestamp;
}

void coldtbl_f64_slots_zero_all(void) {
    s32 slotIdx;
    for (slotIdx = 1; slotIdx >= 0; slotIdx--) {
        coldtbl_ptr.u64_view.slot_vals[slotIdx] = 0;
    }
}

Gfx *seal_tail_consumer(Gfx *dlEmitChanArg, MeshDesc *sealArgPtrArg) {
    if (F5_PTR(struct LightNode, sealArgPtrArg->light_list) != 0 || g_dl_segment_light_list != 0) {
        XformRec *primaryXform = &F5_PTR_LOAD(&xform_rec_array_base_pp, XformRec)[sealArgPtrArg->xform_idx & F5_XFORM_IDX_MASK];
        XformRec *secondaryXform;
        F5_PTR_CELL(void) *cur;
        if (sealArgPtrArg->render_flags & F5_RFLAG_LIT_STAMP_MASK) {
            secondaryXform = &F5_PTR_LOAD(&xform_rec_array_base_pp, XformRec)[sealArgPtrArg->xform_idx2];
        } else {
            secondaryXform = 0;
        }
        if (!(sealArgPtrArg->render_flags & F5_RFLAG_LIGHT_PASS_TWO)) {
            cur = (F5_PTR_CELL(void) *)g_dl_segment_light_list;
            while (cur != 0) {
                xform_rec_vec3_transform(cur, primaryXform, secondaryXform);
                cur = (F5_PTR_CELL(void) *)F5_PTR_LOAD(cur, void);
            }
        }
        cur = (F5_PTR_CELL(void) *)F5_PTR(struct LightNode, sealArgPtrArg->light_list);
        while (cur != 0) {
            xform_rec_vec3_transform(cur, primaryXform, secondaryXform);
            cur = (F5_PTR_CELL(void) *)F5_PTR_LOAD(cur, void);
        }
    }
    return dl_chunk_light_chain_emit(dlEmitChanArg, sealArgPtrArg);
}

void *othermode_flag22e_assign_wrapper(void *dlCur, void *meshDesc, F5_PTR_CELL(void) *dlWatermark) {
    dl_matrix_cmd_pair_emit(meshDesc);
    return cblift_guarded_assign_site(dlCur, meshDesc, dlWatermark, g_dl_othermode_sel_flag);
}

void dl_seg_record_append(SegRecordSrc *rec) {
    /* PC_PORT: Guard g_dl_seg_records[512] so dense widescreen frames cannot overwrite dl_segment_count. */
    if (frame_seg_counter >= 0x200) {
        return;
    }
    g_dl_seg_records[frame_seg_counter].dl_start_addr = rec->dl_start_addr;
    g_dl_seg_records[frame_seg_counter].mtx_a = ring_write_cursor;
    g_dl_seg_records[frame_seg_counter].mtx_b = 0;
    g_dl_seg_records[frame_seg_counter++].desc = (u32)rec;
}

void coldtbl_ctrl_block_init(void) {
    osCreateMesgQueue(((s32 *)(&resource_mgr_port)), ((s32 *)resource_mgr_msgq_buf), 1);
    osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);
    dl_mutex_recursion_count = 0;
    dl_mutex_owner_tcb_w = 0;
}

void free_list_pair_unlink(FreeNode *pHead) {
    FreeNode *pOldFreeHead;
    FreeNode *pTail;
    s32 nodeCount;

    pTail = pHead;
    if (pHead != NULL) {
        nodeCount = 1;
        if (pHead->next != (F5Ptr32)0) {
            do {
                pTail = F5_PTR(FreeNode, pTail->next);
                nodeCount += 1;
            } while (pTail->next != (F5Ptr32)0);
        }
        pOldFreeHead = F5_PTR(FreeNode, dl_arena_freelist_pp);
        pTail->next = (F5Ptr32)(u32)pOldFreeHead;
        if (pOldFreeHead != NULL) {
            pOldFreeHead->prev = (F5Ptr32)(u32)pTail;
        }
        dl_arena_freelist_pp = (F5Ptr32)(u32)pHead;
        pHead->prev = (F5Ptr32)0;
        dl_free_chunk_count_w += nodeCount;
    }
}

Gfx *append_dl_chunk_to_lane_list_and_return_cmds(void) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *head = (F5_PTR_CELL(DisplayListChunk) *)dl_lane_a_chunk_head_ptrs[lane];
    if (F5_PTR_LOAD(head, DisplayListChunk) == 0) {
        F5_PTR_STORE(head, DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_pool_a_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(g_dl_pool_a_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
    return chunk->cmds;
}

Gfx *dl_chunk_pop_head_link_return_cmds(void) {
    s32 otherLane;
    DisplayListChunk *chunk;
    F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *headTbl;
    F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *headSlotPtr;
    DisplayListChunk *oldHead;

    otherLane = dl_arena_owner != F5_RUNNING_THREAD();
    chunk = dl_chunk_pop();
    headTbl = (F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *)dl_lane_b_chunk_head_ptrs;
    headSlotPtr = &headTbl[(u32)otherLane];
    oldHead = F5_PTR_LOAD(F5_PTR_LOAD(headSlotPtr, void), DisplayListChunk);
    if (oldHead != NULL) {
        oldHead->prev = (F5Ptr32)(u32)chunk;
    }
    {
        F5_PTR_CELL(DisplayListChunk) *headCell = F5_PTR_LOAD(headSlotPtr, F5_PTR_CELL(DisplayListChunk));
        oldHead = F5_PTR_LOAD(headCell, DisplayListChunk);
        F5_PTR_STORE(headCell, DisplayListChunk, chunk);
        chunk->next = (F5Ptr32)(u32)oldHead;
    }
    return chunk->cmds;
}

void xform_rec_vec3_transform(LightXformRec *xformRec, f32 *srcVec, f32 *dstVec) {
    u8 type = xformRec->type;
    switch (type) {
    case F5_LIGHT_DIRECTIONAL: {
        f32 *srcDir = xformRec->dir;
        f32 *xformedPrimary = xformRec->xformed_vec;
        math_scalar_util_5(srcVec, srcDir, xformedPrimary);
        vec3_normalize(xformedPrimary);
        if (dstVec != NULL) {
            f32 *xformedAlt = xformRec->xformed_alt;
            math_scalar_util_5(dstVec, srcDir, xformedAlt);
            vec3_normalize(xformedAlt);
        }
        break;
    }
    case F5_LIGHT_POINT:
    case F5_LIGHT_POINT_OMNI: {
        f32 *srcPos = xformRec->pos;
        f32 a, b, c, d, s;
        math_scalar_util_4(srcVec, srcPos, xformRec->xformed_vec);
        d = xformRec->radius;
        a = srcVec[0];
        b = srcVec[3];
        c = srcVec[6];
        s = d * d * ((a * a) + (b * b) + (c * c));
        xformRec->radius_sq = s;
        if (s < 0.0001f) {
            xformRec->radius_sq = 0.0001f;
        }
        if (dstVec != NULL) {
            math_scalar_util_4(dstVec, srcPos, xformRec->xformed_alt);
        }
        break;
    }
    }
}

void reset_stamp_table_heads_and_cursors(void) {
    u32 i;
    g_dl_stamp_gen_tag = 1;
    for (i = 0; i < coldtbl_ptr.stamp_count; i++) {
        F5_PTR(u8, stamp_table_heads_ptr[1])[i] = 0;
    }
    for (i = 0; i < coldtbl_ptr.stamp_count; i++) {
        F5_PTR(u8, stamp_table_heads[1])[i] = 0;
    }
    stamp_tag_cursor_b = 0;
    stamp_tag_cursor_a = 0;
}
