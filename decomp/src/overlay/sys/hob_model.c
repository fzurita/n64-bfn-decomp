/* Merged Pure-C TU: overlay/sys/hob_model (39 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_gfx_flags.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef enum HobEnvMapKind {
    HOB_ENVMAP_CHROME = 1,
    HOB_ENVMAP_LEVEL  = 2
} HobEnvMapKind;

/* HOB load_flags passed to hob_model_load() */
#define HOB_LOAD_FLAG_PRELOAD       0x0001
#define HOB_LOAD_FLAG_INLINE_TEX    0x0002
#define HOB_LOAD_FLAG_STREAM_OPKG   0x0004
#define HOB_LOAD_FLAG_TEX_ANIM_MASK 0x0F00

/* HOB model definition flags (HobModelEntry.flags44 / model_flags) */
#define HOB_MODEL_FLAG_SIMPLE       0x0001
#define HOB_MODEL_FLAG_RESIDENT     0x0002
#define HOB_MODEL_FLAG_HAS_AUX      0x0400
#define HOB_MODEL_FLAG_STREAMED     0x4000
#define HOB_MODEL_FLAG_LOADED       0x8000

/* HOB instance flags (HobInst.flags) */
#define HOB_INST_FLAG_SIMPLE        0x0001
#define HOB_INST_FLAG_NO_REFCOUNT   0x0002
#define HOB_INST_FLAG_POOLED        0x0004
#define HOB_INST_FLAG_DIST_FADE     0x0008
#define HOB_INST_FLAG_KEEP_SLOT     0x0020
#define HOB_INST_FLAG_TAGGED        0x0080
#define HOB_INST_FLAG_EXTRA         0x0100
#define HOB_INST_FLAG_CLONED_MESH   0x1000
#define HOB_INST_FLAG_WRECK_LOD     0x2000
#define HOB_INST_FLAG_STREAM_READY  0x8000

/* HOB mesh / sub-node flags (HobSubNode.flags / HobRelocMeshObj.flags8) */
#define HOB_MESH_FLAG_ACTIVE        0x00000004
#define HOB_MESH_FLAG_DIRTY         0x00000008
#define HOB_MESH_FLAG_RESIDENT      0x00000010
#define HOB_MESH_FLAG_HAS_LOD       0x00010000
#define HOB_MESH_FLAG_EMISSIVE      0x00100000

/* HOB sub-node render_flags (HobSubNode.render_flags) */
#define HOB_RENDER_FLAG_ALPHA_DIRTY 0x00000001
#define HOB_RENDER_FLAG_TRANSLUCENT 0x00000010
#define HOB_RENDER_FLAG_RELOC_CLEAR 0x00000800

/* HOB tree-node transform component flags (HobRelocTreeNode.flags) */
#define HOB_XFORM_FLAG_PIVOT        0x01
#define HOB_XFORM_FLAG_SCALE        0x02
#define HOB_XFORM_FLAG_ROT          0x04
#define HOB_XFORM_FLAG_POS          0x08

/* HOB polygon face flags & header masks (HobFaceHdr / SubPoly) */
#define HOB_FACE_FLAG_QUAD          0x08
#define HOB_FACE_FLAG_VERTEX_COLOR  0x10
#define HOB_FACE_FLAG_RELOC_OPT     0x40
#define HOB_FACE_HDR_COLOR_OFF_MASK 0x3F000U
#define HOB_FACE_HDR_STRIDE_MASK    0x3F000000U
#define HOB_FACE_OFF_MASK           0xFC

/* HOB HMT material, bone link, alpha, and tag constants */
#define HOB_HMT_MAT_FLAG_HAS_TEX    0x0001
#define HOB_BONE_LINK_PARENT_MASK   0xFF000000U
#define HOB_BONE_LINK_CHILD_MASK    0x0000FF00U
#define HOB_BONE_LINK_NEXT_MASK     0x000000FFU
#define HOB_BONE_LINK_IDX_MASK      0xFF
#define HOB_ALPHA_OPAQUE            0xFF
#define HOB_MAT_ENVMAP_MASK         0x0F
#define HOB_MAT_FLAGS_MASK          0xFFFF
#define HOB_TAG_SUFFIX_MASK         0xFF
#define HOB_TAG_ENGINE_PREFIX       0x656E6700 /* "eng\0" */
#define HOB_TAG_GLOW_PREFIX         0x676C7700 /* "glw\0" */
#define HOB_TEX_FMT_RGB24           3

typedef struct {
    u16 next;
    u16 pad2;
    F5_PTR_CELL(void) key;
    F5_PTR_CELL(void) val;
} HobHashNode;
typedef struct {
    F5_PTR_CELL(void) mips[8];      /* 0x00 */
    F5_PTR_CELL(void) aux_data;        /* 0x20 */
    F5_PTR_CELL(void) extra_data;        /* 0x24 */
} HmtTexRec;
typedef struct {
    u16 flags;          /* 0x00 */
    u16 texIdx;         /* 0x02 */
    u8 pad04[0x10];     /* 0x04..0x14 */
} HmtMatRec;
typedef struct {
    u16 matCount;       /* 0x00 */
    u16 pad02;          /* 0x02 */
    F5_PTR_CELL(HmtTexRec *) texTbl;/* 0x04 */
    HmtMatRec mats[1]; /* 0x08 */
} HmtFileHdr;
typedef struct {
    F5_PTR_CELL(void) ptr;          /* 0x00 */
    u32 tag_id;          /* 0x04 */
    u32 extra;          /* 0x08 */
} HobTagEntry;
typedef struct {
    u32 item_flags;          /* 0x00 */
    F5_PTR_CELL(void) ptr;          /* 0x04 */
} HobAnimItem;
typedef struct {
    u16 count0;         /* 0x00 */
    u16 count2;         /* 0x02 */
    u32 pad04;          /* 0x04 */
    F5_PTR_CELL(void) ptrs[1];      /* 0x08 (stride 8 -> pair) */
} HobAnimTable;
typedef struct HobMeshObj {
    F5_PTR_CELL(struct HobMeshObj) next; /* 0x00 */
    u8 pad04[0x24];
    s32 aux_ptr;          /* 0x28 */
} HobMeshObj;
typedef struct {
    u16 groupCount;     /* 0x00 */
    u16 pad02;          /* 0x02 */
    F5_PTR_CELL(HobMeshObj) objs[1]; /* 0x04 */
} HobLodList;
typedef struct HobTreeNode {
    F5_PTR_CELL(struct HobTreeNode) next; /* 0x00 */
    u32 tag_id;          /* 0x04 */
    u32 child;          /* 0x08 */
    F5_PTR_CELL(HobMeshObj *) mesh_list_ptr;/* 0x0C */
} HobTreeNode;
typedef struct {
    u8 name[0x10];      /* 0x00 (+0x08) */
    F5_PTR_CELL(HobTreeNode) root; /* 0x10 (+0x18) */
    F5_PTR_CELL(HobAnimTable) anim;/* 0x14 (+0x1C) */
    F5_PTR_CELL(HobLodList) lods[5];/* 0x18..0x28 (+0x20..+0x30) */
    F5_PTR_CELL(void) bone_names;        /* 0x2C (+0x34) */
    F5_PTR_CELL(HobTagEntry) tags; /* 0x30 (+0x38) */
    F5_PTR_CELL(void) hardpoints;        /* 0x34 (+0x3C) */
    u8 pad38[0x08];     /* 0x38..0x3F */
    F5_PTR_CELL(void) anim_extra;        /* 0x40 (+0x48) */
    u16 flags44;        /* 0x44 (+0x4C) */
    s16 state_idx;          /* 0x46 (+0x4E) */
    u16 pad48;          /* 0x48 (+0x50) */
    s16 ref_count;          /* 0x4A (+0x52) */
    u16 pad4C;          /* 0x4C (+0x54) */
    u8 lodCount;        /* 0x4E (+0x56) */
    u8 fx_type;           /* 0x4F (+0x57) */
    u8 pad50[0x14];     /* 0x50..0x63 */
    F5_PTR_CELL(void) clone_state64;        /* 0x64 (+0x6C) */
    u8 pad68[0x18];     /* 0x68..0x7F */
} HobModelEntry;
typedef struct {
    u16 count;          /* 0x00 */
    u16 pad02;          /* 0x02 */
    s32 dataSize;       /* 0x04 */
    HobModelEntry entries[1]; /* 0x08 */
} HobFileHdr;
typedef struct {
    u16 next;           /* 0x00 */
    u16 pad02;          /* 0x02 */
    F5_PTR_CELL(HobModelEntry) entry;/* 0x04 */
    F5_PTR_CELL(HobFileHdr) file;  /* 0x08 */
} HobLoadHashNode;
typedef struct {
    u16 next;
    u16 pad2;
    F5_PTR_CELL(u8) key;
    F5_PTR_CELL(void) val;
} HobFindHashNode;
typedef struct HobInstHashNode {
    u16 next;
    u16 pad2;
    F5_PTR_CELL(struct HobModelDef) def;
    u32 val;
} HobInstHashNode;
typedef struct HobBoneSrcData {
    u8 pad0[0x14];
    u8 mat[0x30];
} HobBoneSrcData;
typedef struct HobNodeSrcEntry {
    u32 links;
    F5_PTR_CELL(HobBoneSrcData) data;
} HobNodeSrcEntry;
typedef struct HobModelGeom {
    u16 nodeCount;
    u16 subCount;
    HobNodeSrcEntry entries[1];
} HobModelGeom;
struct HobSubNode;
typedef struct HobSubList {
    u32 hdr;
    F5_PTR_CELL(struct HobSubNode) entries[1];
} HobSubList;
typedef struct HobModelDef {
    u8 name[0x14];
    F5_PTR_CELL(HobModelGeom) geom;
    F5_PTR_CELL(HobSubList) subList;
    u8 pad1C[0x28];
    u16 flags;
    u8 pad46[4];
    u16 refCount;
    u8 pad4C[3];
    u8 fx_type;
} HobModelDef;
typedef struct HobSubNode {
    F5_PTR_CELL(struct HobSubNode) next; /* 0x00 */
    F5_PTR_CELL(struct HobSubNode) src;  /* 0x04 */
    u32 flags;                /* 0x08 */
    u32 render_flags;                 /* 0x0C */
    u32 aux_flags;                /* 0x10 */
    u8 color_r;                 /* 0x14 */
    u8 color_g;                 /* 0x15 */
    u8 color_b;                 /* 0x16 */
    u8 alpha_val;                 /* 0x17 */
    u32 render_state;                /* 0x18 */
    u8 pad1C[0x28];           /* 0x1C..0x44 */
} HobSubNode;
typedef struct HobBoneNode {
    F5_PTR_CELL(struct HobBoneNode) parent; /* 0x00 */
    F5_PTR_CELL(struct HobBoneNode) child;  /* 0x04 */
    F5_PTR_CELL(struct HobBoneNode) next;   /* 0x08 */
    F5_PTR_CELL(void) subs_ref;                /* 0x0C */
    F5_PTR_CELL(HobSubNode) subs;           /* 0x10 */
    u8 mat[0x30];                /* 0x14..0x44 */
} HobBoneNode;
typedef struct HobInst {
    F5_PTR_CELL(HobModelDef) def;  /* 0x00 */
    F5_PTR_CELL(void) dist_table;         /* 0x04 */
    u16 flags;          /* 0x08 */
    u8 sub_state;            /* 0x0A */
    u8 alpha;            /* 0x0B */
    u8 lod;            /* 0x0C */
    u8 slot_id;            /* 0x0D */
    u16 anim_id;           /* 0x0E */
    HobBoneNode nodes[1]; /* 0x10 */
} HobInst;
typedef struct HobFaceListNode {
    F5_PTR_CELL(struct HobFaceListNode) next;
    s32 aux_ptr;
    F5_PTR_CELL(u8) ptr;
    s32 cnt;
} HobFaceListNode;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(void *) lod0_list;
    u8 pad1C[0x33];
    u8 fx_type;
} HobCloneModelDef;
typedef struct {
    u16 next;
    u16 pad2;
    F5_PTR_CELL(HobCloneModelDef) key;
    F5_PTR_CELL(void) val;
} HobCloneHashNode;
typedef struct {
    F5_PTR_CELL(HobCloneModelDef) def;
    F5_PTR_CELL(void) dist_table;
    s16 flags;
    u8 sub_state;
    u8 alpha;
    u8 lod;
    u8 slot_id;
    u16 anim_id;
    s32 root_parent;
    s32 root_child;
    s32 root_next;
    F5_PTR_CELL(void) subs_ptr_ref;
    F5_PTR_CELL(void) aux_data;
    u8 pad24[0x30];
} HobClonePrefix;
typedef struct {
    F5_PTR_CELL(HobCloneModelDef) def;
    F5_PTR_CELL(void) dist_table;
    s16 flags;
    u8 sub_state;
    u8 alpha;
    u8 lod;
    u8 slot_id;
    u16 anim_id;
    s32 root_parent;
    s32 root_child;
    s32 root_next;
    F5_PTR_CELL(void) subs_ptr_ref;
    F5_PTR_CELL(void) aux_data;
    u8 pad24[0x30];
    s32 clone_next;
    s32 clone_src;
    u32 clone_flags;
    s32 clone_lod_flags;
    s32 clone_aux_state;
    s32 clone_color_rgba;
    s32 clone_render_state;
    s32 clone_pending_a;
    F5_PTR_CELL(u8) clone_mesh_list;
} HobCloneInst;
typedef struct {
    u8 pad0[8];
    u32 flags;
} HobChunkNode;
typedef struct {
    u16 count;
    u16 pad2;
    F5_PTR_CELL(HobChunkNode) ptrs[1];
} HobChunkTable;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(HobChunkTable) lods[4];
    u8 pad28[0x1C];
    u16 model_flags;
    u8 pad46[4];
    u16 ref_count;
    u8 pad4C[3];
    u8 fx_type;
} HobDestroyModelDef;
typedef struct {
    F5_PTR_CELL(HobDestroyModelDef) def;
    u8 pad4[4];
    u16 flags;
    u8 padA[3];
    u8 slot_id;
    u8 padE[0x8A];
} HobDestroyInst;
typedef struct 
{
    u8 pad0[8];
    u32 flags;
} HobEvictChunk;
typedef struct 
{
    u16 count;
    u16 pad2;
    F5_PTR_CELL(HobEvictChunk) ptrs[1];
} HobEvictList;
typedef struct 
{
  F5_PTR_CELL(HobEvictList) arr[4];
} HobEvictLists;
typedef struct 
{
    u8 pad0[0x18];
    HobEvictLists lists;
    u8 pad28[0x1C];
    u16 model_flags;
} HobEvictModelDef;
typedef struct 
{
    u16 next;
    u16 pad2;
    F5_PTR_CELL(HobEvictModelDef) obj;
    u32 pad8;
} HobEvictHashNode;
typedef struct 
{
  F5_PTR_CELL(HobEvictModelDef) obj;
} HobEvictInst;
typedef struct {
    u16 next;
    u16 pad2;
    F5_PTR_CELL(u8) key;
    F5_PTR_CELL(void) val;
} HobSimpleHashNode;
typedef struct {
    u8 pad0[0x10];
    f32 max_dist_sq;
} HobCullDistCfg;
typedef struct {
    s32 def;
    F5_PTR_CELL(HobCullDistCfg) dist_cfg;
    u16 flags;
    u8 padA[3];
    u8 slot_id;
    u8 padE[0x3A];
    f32 x;
    f32 y;
    f32 z;
} HobCullInst;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x24];
    f32 p3[4];
    f32 p2[4];
    f32 p4[4];
    f32 p1[4];
    f32 p0[4];
} HobFrustumCam;
typedef struct {
    s32 head;
    F5_PTR_CELL(HobFrustumCam) cam;
    u8 pad8[0x128];
} HobViewportSlot;
typedef struct {
    HobViewportSlot items[2];
} HobViewportList;
typedef struct HobVisSubNode {
    F5_PTR_CELL(struct HobVisSubNode) next; /* 0x00 */
    u32 src;                  /* 0x04 */
    u32 flags;                /* 0x08 */
    u32 render_flags;                 /* 0x0C */
    u8 pad10[7];
    u8 alpha;                 /* 0x17 */
    u8 pad18[0x2C];           /* 0x18..0x44 */
} HobVisSubNode;
typedef struct HobVisBoneNode {
    u8 pad0[0x10];
    F5_PTR_CELL(HobVisSubNode) subs;        /* 0x10 */
    u8 pad14[0x30];           /* 0x14..0x44 */
} HobVisBoneNode;
typedef struct HobVisLodList {
    u16 group_count;
    u16 subCount;
    F5_PTR_CELL(void) entries[1];
} HobVisLodList;
typedef struct HobVisModelGeom {
    u16 nodeCount;
    u16 subCount;
} HobVisModelGeom;
typedef struct HobVisModelDef {
    u8 pad0[0x14];
    F5_PTR_CELL(HobVisModelGeom) geom;      /* 0x14 */
    F5_PTR_CELL(HobVisLodList) lods[1];     /* 0x18 */
    u8 pad1C[0x32];
    u8 lodCount;              /* 0x4E */
} HobVisModelDef;
typedef struct HobVisInst {
    F5_PTR_CELL(HobVisModelDef) def;        /* 0x00 */
    F5_PTR_CELL(f32) distTable;           /* 0x04 */
    u16 flags;                /* 0x08 */
    u8 sub_state;                  /* 0x0A */
    u8 alpha;                 /* 0x0B */
    u8 lod;                   /* 0x0C */
    u8 padD[3];
    HobVisBoneNode nodes[1];    /* 0x10 */
} HobVisInst;
typedef struct HobScaledSubNode {
    F5_PTR_CELL(struct HobScaledSubNode) next; /* 0x00 */
    u32 src;                  /* 0x04 */
    u32 flags;                /* 0x08 */
    u32 render_flags;                 /* 0x0C */
    u8 pad10[7];
    u8 alpha;                 /* 0x17 */
    u8 pad18[0x2C];           /* 0x18..0x44 */
} HobScaledSubNode;
typedef struct HobScaledBoneNode {
    u8 pad0[0x10];
    F5_PTR_CELL(HobScaledSubNode) subs;        /* 0x10 */
    u8 mat[0x30];             /* 0x14..0x44 */
} HobScaledBoneNode;
typedef struct HobScaledLodList {
    u16 group_count;
    u16 subCount;
    F5_PTR_CELL(void) entries[1];
} HobScaledLodList;
typedef struct HobScaledModelGeom {
    u16 nodeCount;
    u16 subCount;
} HobScaledModelGeom;
typedef struct HobScaledModelDef {
    u8 pad0[0x14];
    F5_PTR_CELL(HobScaledModelGeom) geom;      /* 0x14 */
    F5_PTR_CELL(HobScaledLodList) lods[1];     /* 0x18 */
    u8 pad1C[0x32];
    u8 lodCount;              /* 0x4E */
    u8 pad4F;
    f32 scale;                /* 0x50 */
} HobScaledModelDef;
typedef struct HobScaledInst {
    F5_PTR_CELL(HobScaledModelDef) def;        /* 0x00 */
    F5_PTR_CELL(f32) distTable;           /* 0x04 */
    u16 flags;                /* 0x08 */
    u8 sub_state;                  /* 0x0A */
    u8 alpha;                 /* 0x0B */
    u8 lod;                   /* 0x0C */
    u8 padD[3];
    HobScaledBoneNode nodes[1];    /* 0x10 */
} HobScaledInst;
typedef struct {
    Vec3f pos;
    Vec3f dir1;
    Vec3f dir2;
} HardpointData;
typedef struct {
    f32 m[3][4];
} Mtx3x4;
typedef struct HobHpBone {
    u8 pad0[0x4];
    F5_PTR_CELL(struct HobHpBone) parent;
    u8 pad8[0xC];
    Mtx3x4 mtx;
} HobHpBone;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(u8) hardpoints;
} HobHpModelDef;
typedef struct {
    F5_PTR_CELL(HobHpModelDef) model;
    u8 pad4[0xC];
    HobHpBone bones[1];
} HobHpInst;
typedef struct {
    u8 name[7];
    u8 count;
} EntryHdr;
typedef struct {
    u8 name[6];
    u8 boneIdx;
    u8 count;
    HardpointData data[1];
} HardpointEntry;
typedef struct HobHpIdxBone {
    u8 pad0[0x4];
    F5_PTR_CELL(struct HobHpIdxBone) parent;
    u8 pad8[0xC];
    Mtx3x4 mtx;
} HobHpIdxBone;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(u8) hardpoints;
} HobHpIdxModelDef;
typedef struct {
    F5_PTR_CELL(HobHpIdxModelDef) model;
    u8 pad4[0xC];
    HobHpIdxBone bones[1];
} HobHpIdxInst;
typedef struct {
    u32 poly_flags;
    u32 poly_hdr;
    u32 mat_word;
} SubPoly;
typedef struct HobRelocMesh {
    F5_PTR_CELL(struct HobRelocMesh) next;
    s32 aux_ptr;
    F5_PTR_CELL(u8) faces;
    u32 face_count;
} HobRelocMesh;
typedef struct HobRelocMeshObj {
    F5_PTR_CELL(struct HobRelocMeshObj) next;
    u8 pad4[0x4];
    u32 flags8;
    u32 flagsC;
    u8 pad10[0x10];
    F5_PTR_CELL(HobRelocMesh) mesh;
    s32 extra_data;
    s32 aux_ptr;
} HobRelocMeshObj;
typedef struct {
    F5_PTR_CELL(HobRelocMeshObj) node;
    s32 tag_id;
    s32 extra;
} HobRelocTagEntry;
typedef struct HobRelocTreeNode {
    F5_PTR_CELL(struct HobRelocTreeNode) next;  /* 0x00 */
    s32 parent;               /* 0x04 */
    F5_PTR_CELL(struct HobRelocTreeNode) child; /* 0x08 */
    s32 mesh_list_ref;               /* 0x0C */
    u32 mesh_list;              /* 0x10 */
    f32 mtx[3][4];          /* 0x14 */
    u32 flags;              /* 0x44 */
    f32 pivotX;             /* 0x48 */
    f32 pivotY;             /* 0x4C */
    f32 pivotZ;             /* 0x50 */
    f32 scaleX;             /* 0x54 */
    f32 scaleY;             /* 0x58 */
    f32 scaleZ;             /* 0x5C */
    f32 quat[4];            /* 0x60 */
    f32 posX;               /* 0x70 */
    f32 posY;               /* 0x74 */
    f32 posZ;               /* 0x78 */
} HobRelocTreeNode;
typedef struct {
    f32 r;
    f32 g;
    f32 b;
} HobColorScale;
typedef struct {
    s32 flags;
    u32 hdr;
} HobFaceHdr;
typedef struct HobColorMesh {
    F5_PTR_CELL(struct HobColorMesh) next;  /* 0x00 */
    u8 pad4[4];
    F5_PTR_CELL(HobFaceHdr) faces;        /* 0x08 */
    u32 faceCount;          /* 0x0C */
} HobColorMesh;
typedef struct HobColorObj {
    F5_PTR_CELL(struct HobColorObj) next;   /* 0x00 */
    u8 pad4[0x1C];
    F5_PTR_CELL(HobColorMesh) meshes;       /* 0x20 */
} HobColorObj;
typedef struct {
    u8 pad0[0x8];
    u32 flags;
} HobGlowMeshNode;
typedef struct {
    u16 count;
    u16 pad2;
    F5_PTR_CELL(HobGlowMeshNode) nodes[1];
} HobGlowNodeList;
typedef struct {
    F5_PTR_CELL(HobGlowMeshNode) node;
    u32 tag;
    s32 extra;
} HobGlowTagEntry;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(HobGlowNodeList) lists[4];
    u8 pad28[0x8];
    F5_PTR_CELL(HobGlowTagEntry) entries;
} HobGlowModelDef;
typedef struct {
    F5_PTR_CELL(u8) data;       /* 0x00 */
    u8 pad4[0x24];
    u16 width;      /* 0x28 */
    u16 height;     /* 0x2A */
    u8 pad2C[4];
    s32 flags;      /* 0x30 */
} HobRgbTex;
typedef struct {
    u16 r;
    u16 g;
    u16 b;
    u8 pad[0x3A];
} HobRgbPixelBuf;
typedef struct HobEmitRec {
    F5_PTR_CELL(struct HobEmitRec) next;
} HobEmitRec;
typedef struct HobEmitTreeNode {
    F5_PTR_CELL(struct HobEmitTreeNode) next;
    s32 parent;
    F5_PTR_CELL(struct HobEmitTreeNode) child;
    F5_PTR_CELL(HobEmitRec *) list;
} HobEmitTreeNode;
typedef struct {
    F5_PTR_CELL(HobEmitRec) rec;
    s32 tag_id;
    s32 extra;
} FilterEntry;
typedef struct {
    u8 pad0[8];
    u32 flags;
    u32 render_flags;
} HobSimpleSrcItem;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(HobSimpleSrcItem) first_item;
} HobSimpleSrcList;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(HobSimpleSrcList) lod0_list;
    u8 pad1C[0x2E];
    u16 ref_count;
    u8 pad4C[3];
    u8 fx_type;
} HobSimpleModelDef;
typedef struct HobSimpleSubNode {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) src;
    u32 flags;
    u32 render_flags;
    F5_PTR_CELL(struct HobSimpleSubNode) aux_sub;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 alpha_val;
    F5_PTR_CELL(void) render_state;
    u8 pad1C[0x28];
} HobSimpleSubNode;
typedef struct {
    F5_PTR_CELL(HobSimpleModelDef) def;
    F5_PTR_CELL(void) dist_table;
    u16 flags;
    u8 sub_state;
    u8 alpha;
    u8 lod;
    u8 slot_id;
    u16 anim_id;
    F5_PTR_CELL(void) root_parent;
    F5_PTR_CELL(void) root_child;
    F5_PTR_CELL(void) root_next;
    F5_PTR_CELL(HobSimpleSubNode *) subs_ptr_ref;
    F5_PTR_CELL(HobSimpleSubNode) aux_data;
    u8 pad24[0x30];
    HobSimpleSubNode node;
} HobSimpleInst;
typedef struct HobLodBoneNode {
    F5_PTR_CELL(struct HobLodBoneNode) next;
    F5_PTR_CELL(void) src;
    u8 pad8[8];
    F5_PTR_CELL(struct HobLodBoneNode) subs;
    u8 pad14[0x30];
} HobLodBoneNode;
typedef struct {
    u16 node_count;
    u16 sub_count;
} HobLodGeomInfo;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(HobLodGeomInfo) geom;
    F5_PTR_CELL(s32) lods[1];
} HobLodModelDef;
typedef struct {
    F5_PTR_CELL(HobLodModelDef) def;
    u8 pad4[4];
    u16 flags;
    u8 padA[2];
    s8 lod;
    u8 padD[3];
    HobLodBoneNode nodes[1];
} HobLodInst;
typedef struct HobWreckBoneNode {
    F5_PTR_CELL(struct HobWreckBoneNode) next;
    F5_PTR_CELL(void) src;
    F5_PTR_CELL(void) next_sibling;
    u8 padC[4];
    F5_PTR_CELL(struct HobWreckBoneNode) subs;
    u8 pad14[0x30];
} HobWreckBoneNode;
typedef struct {
    u16 node_count;
    u16 sub_count;
} HobWreckGeomInfo;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(HobWreckGeomInfo) geom;
    u8 pad18[0x10];
    F5_PTR_CELL(s32) aux_ptr;
} HobWreckModelDef;
typedef struct {
    F5_PTR_CELL(HobWreckModelDef) def;
    u8 pad4[4];
    u16 flags;
    u8 padA[6];
    HobWreckBoneNode nodes[1];
} HobWreckInst;
typedef struct {
    u8 pad0[0x44];
    u16 model_flags;
    u8 pad46[6];
    u16 use_count;
} HobDrawModelDef;
typedef struct {
    F5_PTR_CELL(HobDrawModelDef) def;
    u8 pad4[4];
    u16 flags;
    u8 sub_state;
    u8 alpha;
    u8 padC[4];
    F5_PTR_CELL(void) draw_next;
} HobDrawInst;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} HobRgba8;
typedef struct {
    u8 pad0[0x0C];
    F5_PTR_CELL(F5_PTR_CELL(HobColorObj)) mesh_obj_ref;
} HobTintTreeNode;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(HobTintTreeNode) root;
} HobTintModelDef;
typedef struct {
    F5_PTR_CELL(HobTintModelDef) def;
    u8 pad4[0x1C];
    F5_PTR_CELL(HobColorObj) cloned_obj;
} HobTintInst;
typedef struct HobFlagTreeNode {
    F5_PTR_CELL(struct HobFlagTreeNode) next;
    u32 pad04;
    F5_PTR_CELL(struct HobFlagTreeNode) child;
    F5_PTR_CELL(F5_PTR_CELL(HobRelocMeshObj)) mesh_list_ptr;
} HobFlagTreeNode;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) draw_lists[0x4A];
} HobDrawViewportList;
typedef struct {
    u8 pad0[0x44];
} HobNamedBoneNode;
typedef struct {
    u8 pad0[8];
    struct {
        s32 node_id;
        s32 data_ptr;
    } entries[1];
} HobNamedGeomInfo;
typedef struct {
    u8 name[9];
    u8 idx;
} HobBoneNameTag;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(HobNamedGeomInfo) geom;
    u8 pad18[0x14];
    F5_PTR_CELL(HobBoneNameTag) bone_names;
} HobNamedModelDef;
typedef struct {
    F5_PTR_CELL(HobNamedModelDef) def;
    u8 pad4[0xC];
    HobNamedBoneNode nodes[1];
} HobNamedInst;
typedef struct HobTagMeshItem {
    F5_PTR_CELL(struct HobTagMeshItem) next;
    s32 src_mesh;
} HobTagMeshItem;
typedef struct HobTagTreeNode {
    F5_PTR_CELL(struct HobTagTreeNode) next;
    u8 pad4[4];
    F5_PTR_CELL(struct HobTagTreeNode) child;
    F5_PTR_CELL(HobTagMeshItem *) items;
} HobTagTreeNode;
typedef struct {
    s32 mesh_ptr;
    u8 name[8];
} HobTagNameEntry;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(HobTagNameEntry) tag_entries;
} HobTagModelDef;
typedef struct {
    F5_PTR_CELL(HobTagModelDef) def;
    u8 pad4[0xC];
    HobTagTreeNode root;
} HobTagInst;
typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx4x3;
typedef struct HobWorldBoneNode {
    u8 pad0[4];
    F5_PTR_CELL(struct HobWorldBoneNode) parent;
    u8 pad8[0xC];
    Mtx4x3 mtx;
} HobWorldBoneNode;
typedef struct {
    u8 pad0[0x44];
    u32 model_flags;
    Vec3f pivot_pos;
} HobPivotSpec;
typedef struct {
    u8 pad0[0x38];
    f32 bounding_radius;
} HobRadiusModelDef;
typedef struct {
    F5_PTR_CELL(HobRadiusModelDef) def;
} HobRadiusInst;
typedef struct HobHardpointIter {
    s8 name_first;
    u8 pad_0[0x5];
    s16 count;
    F5_PTR_CELL(void) next_entry;
} HobHardpointIter;
typedef struct HobSearchMeshItem {
    F5_PTR_CELL(struct HobSearchMeshItem) next;
    s32 src_mesh;
} HobSearchMeshItem;
typedef struct HobSearchTreeNode {
    F5_PTR_CELL(struct HobSearchTreeNode) next;
    u8 pad4[4];
    F5_PTR_CELL(struct HobSearchTreeNode) child;
    F5_PTR_CELL(HobSearchMeshItem *) items;
} HobSearchTreeNode;

extern u8 g_is_low_ram_4mb;
extern u16 g_envmap_chrome_tex;
extern u16 g_envmap_level_tex;
extern s32 g_hob_pool_active_count;
extern u8 g_hob_slot_free_stack[];
extern u16 g_hob_slot_free_top;
extern u16 g_hob_hash_free_head;
extern u16 g_hob_hash_capacity;
extern u16 g_hob_tagged_inst_count;
extern u16 g_hob_extra_inst_count;
extern u8 g_hob_inst_free_stack[];
extern u8 g_hob_inst_free_count;
extern s32 g_data_drive;
extern u16 g_hob_tpool_tex_ids[];
extern u8 g_is_indoor_sector_level;

extern void opkg_cache_init(void);
extern void tex_anim_init(void);
extern s32 drive_entry_stored_size(s32, char *);
extern void drive_ring_post_close(s32);
extern s32 drive_ring_post_open(s32, s32, char *, s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern void opkg_cache_register_model(HobModelEntry *, char *, HobFileHdr *, HobFileHdr *, u16 *);
extern u16 tpool_register_texture(void *);
extern void *tpool_tex_data_ptr(void *);
extern u16 tpool_get_texmat_id(u16);
extern void tpool_io_lock(void);
extern void tpool_io_unlock(void);
extern void anim_bind_model_nodes(void *);
extern u16 tex_anim_register_tex(HmtMatRec *, HmtTexRec *, u32);
extern void tex_anim_shutdown_noop(HobModelEntry *, u32);
extern void heap_free(void *);
extern void sprintf(char *, const char *, const char *);
extern u16 tex_desc_relay(HmtMatRec *, HmtTexRec *);
extern void c_memcpy(void *, void *, s32);
extern void tex_anim_detach_model(HobDestroyModelDef *, HobDestroyInst *, u8);
extern s32 world_sector_cull_hob(HobCullInst *, Vec3f *, f32);
extern void pose_to_mtx34_scaled(void *, s32, f32);
extern void mtx34_rotate_vec3(Mtx3x4 *, Vec3f *, Vec3f *);
extern f32 vec3_normalize(Vec3f *);
extern void matrix_identity_init(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void mtx34_apply_quat(void *, f32 *);
extern void opkg_cache_shutdown(void);
extern void tex_anim_reset(void);
extern void hob_inst_set_alpha_clamped(HobDrawInst *, s32);
void hob_mesh_list_relocate(HobRelocMeshObj *mesh_node, s32 source_base, s32 mesh_base, u16 *material_handles, HobRelocTagEntry *tags, s32 set_flags);
void hob_node_tree_relocate(HobRelocTreeNode *tree_node, u32 source_base, u32 mesh_base, u32 material_handles, u32 tags, s32 set_flags);
void hob_mesh_scale_vertex_colors(HobColorObj *color_obj, HobColorScale *color_scale);
void hob_model_mark_glow_meshes(HobGlowModelDef *model_def);
s32 hob_tex_downsample_half(HobRgbTex *texture);
void hob_node_tree_emit_meshes(HobEmitTreeNode *node, FilterEntry *filter);
void hob_inst_enqueue_draw(HobDrawViewportList *viewport, HobDrawInst *model_instance, s32 visibility_mask, s32 draw_layer);
void hob_mesh_list_set_flags(HobRelocMeshObj *mesh, s32 set_flags, s32 clear_flags, s32 set_flags_high, s32 clear_flags_high);
void hob_node_tree_set_flags(HobFlagTreeNode *node, s32 set_flags, s32 clear_flags, s32 set_flags_high, s32 clear_flags_high);
void hob_node_tree_scale_colors(HobFlagTreeNode *node, HobColorScale *color_scale);
HobSearchMeshItem *hob_node_tree_find_mesh(HobSearchTreeNode *node, s32 target);

extern void *heap_alloc(u32, u16);
extern F5_PTR_CELL(u8) g_hob_hash_nodes;
extern F5_PTR_CELL(void) g_hob_inst_pool;
extern void record_emit_driver(s32);
extern u8 k_hob_default_lod_dist_sq[];
extern void node_pending_pair_clear(void *);
extern void tex_anim_attach_model(s32, void *, u16);
extern void desc_chunk_list_append(void *);
extern void mtx34_mul(void *, void *, void *);
extern void mtx34_transform_point(void *, void *, void *);

void hob_model_init(u16 chrome_texture, u16 level_texture) {
    extern u16 g_hob_hash_buckets[];

    s32 i;
    g_hob_hash_capacity = (g_is_low_ram_4mb != 0) ? 0x60 : 0x80;
    F5_PTR_SET(g_hob_hash_nodes, void, (void *)(heap_alloc(g_hob_hash_capacity * sizeof(HobHashNode), 0)));
    for (i = 0; i < g_hob_hash_capacity; i++) {
        ((HobHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[i].next = i + 1;
    }
    ((HobHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[g_hob_hash_capacity - 1].next = 0xFFFF;
    for (i = 0; i < 25; i++) {
        g_hob_hash_buckets[i] = 0xFFFF;
    }
    for (i = 0; i < 0x80; i++) {
        g_hob_slot_free_stack[i] = i + 1;
    }
    g_hob_slot_free_top = 0x7F;
    g_hob_hash_free_head = 0;
    g_hob_extra_inst_count = 0;
    g_hob_tagged_inst_count = 0;
    F5_PTR_SET(g_hob_inst_pool, void, (void *)(heap_alloc(0x3900, 0)));
    for (i = 0; i < 0x60; i++) {
        g_hob_inst_free_stack[i] = i;
    }
    g_hob_inst_free_count = 0x60;
    g_hob_pool_active_count = 0;
    opkg_cache_init();
    g_envmap_chrome_tex = chrome_texture;
    g_envmap_level_tex = level_texture;
    tex_anim_init();
}

void hob_model_load(const char *model_name, u32 color_scale, u16 load_flags, s32 set_flags, s32 clear_flags, u32 set_flags_high, s32 clear_flags_high) {
    extern u16 g_hob_hash_buckets[];

    char pathBuf[0x80];
    s32 size;
    s32 fd;
    HmtFileHdr *hmt;
    HobFileHdr *hobOrig;
    u16 *matHandles;
    s32 i;
    HobFileHdr *hob;
    s32 j;
    s32 k;
    F5_PTR_CELL(HmtTexRec) *tbl;
    HobTagEntry *tags;
    HobFileHdr *hobSrc;
    s32 isFlag1;
    s32 lodIdx;
    HobAnimTable *at;

    sprintf(pathBuf, "%s_HMT", model_name);
    size = drive_entry_stored_size(g_data_drive, pathBuf);
    hmt = (HmtFileHdr *)heap_alloc(size, 4);
    isFlag1 = load_flags & HOB_LOAD_FLAG_PRELOAD;
    if (hmt == NULL) {
        hmt = (HmtFileHdr *)heap_alloc(size, 0);
    }
    fd = drive_ring_post_open(0, g_data_drive, pathBuf, 0);
    drive_ring_post_read(0, fd, 0, size, hmt);
    drive_ring_post_close(fd);

    if (F5_PTR_GET(hmt->texTbl, HmtTexRec *) != NULL) {
        tbl = (F5_PTR_CELL(HmtTexRec) *)((u8 *)hmt + (u32)F5_PTR_GET(hmt->texTbl, HmtTexRec *));
        F5_PTR_SET(hmt->texTbl, HmtTexRec *, (HmtTexRec **)tbl);
        i = 0;
        while (F5_PTR_GET(tbl[i], HmtTexRec) != NULL) {
            HmtTexRec *tex = (HmtTexRec *)((u8 *)hmt + (u32)F5_PTR_GET(tbl[i], HmtTexRec));
            F5_PTR_SET(tbl[i], HmtTexRec, tex);
            if (load_flags & (HOB_LOAD_FLAG_TEX_ANIM_MASK | HOB_LOAD_FLAG_INLINE_TEX)) {
                if (F5_PTR_GET(tex->aux_data, void) != NULL) {
                    F5_PTR_SET(tex->aux_data, void, (void *)((u32)F5_PTR_GET(tex->aux_data, void) + (u32)tex));
                }
                if (F5_PTR_GET(F5_PTR_GET(tbl[i], HmtTexRec)->extra_data, void) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(tbl[i], HmtTexRec)->extra_data, void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(tbl[i], HmtTexRec)->extra_data, void) + (u32)F5_PTR_GET(tbl[i], HmtTexRec)));
                }
                for (k = 0; k < 8; k++) {
                    if (F5_PTR_GET(F5_PTR_GET(tbl[i], HmtTexRec)->mips[k], void) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(tbl[i], HmtTexRec)->mips[k], void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(tbl[i], HmtTexRec)->mips[k], void) + (u32)F5_PTR_GET(tbl[i], HmtTexRec)));
                    }
                }
                if (g_is_low_ram_4mb != 0 && !(load_flags & HOB_LOAD_FLAG_TEX_ANIM_MASK)) {
                    hob_tex_downsample_half(F5_PTR_GET(tbl[i], HmtTexRec));
                }
            }
            i++;
        }
    }

    if (hmt->matCount != 0) {
        matHandles = (u16 *)heap_alloc((hmt->matCount + 1) * 2, 4);
        if (matHandles == NULL) {
            matHandles = (u16 *)heap_alloc((hmt->matCount + 1) * 2, 0);
        }
        if (load_flags & (HOB_LOAD_FLAG_TEX_ANIM_MASK | HOB_LOAD_FLAG_INLINE_TEX)) {
            tbl = (F5_PTR_CELL(HmtTexRec) *)F5_PTR_GET(hmt->texTbl, HmtTexRec *);
            for (i = 0; i < hmt->matCount; i++) {
                if (hmt->mats[i].flags & HOB_HMT_MAT_FLAG_HAS_TEX) {
                    if ((load_flags & HOB_LOAD_FLAG_TEX_ANIM_MASK) == 0) {
                        matHandles[i] = tex_desc_relay(&hmt->mats[i], F5_PTR_GET(tbl[hmt->mats[i].texIdx], HmtTexRec));
                    } else {
                        u16 h = tex_anim_register_tex(&hmt->mats[i], F5_PTR_GET(tbl[hmt->mats[i].texIdx], HmtTexRec), (u32)(load_flags & HOB_LOAD_FLAG_TEX_ANIM_MASK) >> 8);
                        if (h == INVALID_IDX_U16) {
                            matHandles[i] = (tex_desc_relay(&hmt->mats[i], F5_PTR_GET(tbl[hmt->mats[i].texIdx], HmtTexRec)));
                        } else {
                            matHandles[i] = (h);
                        }
                    }
                } else {
                    matHandles[i] = tex_desc_relay(&hmt->mats[i], NULL);
                }
            }
        } else {
            u16 *extra;
            tbl = (F5_PTR_CELL(HmtTexRec) *)F5_PTR_GET(hmt->texTbl, HmtTexRec *);
            while (F5_PTR_GET(*tbl, HmtTexRec) != NULL) {
                tbl++;
            }
            extra = (u16 *)(tbl + 1);
            if (*extra != 0) {
                u16 *dst = g_hob_tpool_tex_ids;
                do {
                    *dst = tpool_register_texture(extra);
                    extra = (u16 *)tpool_tex_data_ptr(extra);
                    dst++;
                } while (*extra != 0);
            }
            for (i = 0; i < hmt->matCount; i++) {
                if (hmt->mats[i].flags & HOB_HMT_MAT_FLAG_HAS_TEX) {
                    matHandles[i] = tpool_get_texmat_id(g_hob_tpool_tex_ids[hmt->mats[i].texIdx]);
                } else {
                    matHandles[i] = 0;
                }
            }
        }
        matHandles[i] = INVALID_IDX_U16;
        heap_free(hmt);

        sprintf(pathBuf, "%s_HOB", model_name);
        size = drive_entry_stored_size(g_data_drive, pathBuf);
        hob = (HobFileHdr *)heap_alloc(size, (isFlag1 || (load_flags & HOB_LOAD_FLAG_STREAM_OPKG)) ? 4 : 0x10);
        if (hob == NULL) {
            hob = (HobFileHdr *)heap_alloc(size, 0x10);
        }
        hobSrc = hob;
        fd = drive_ring_post_open(0, g_data_drive, pathBuf, 0);
        drive_ring_post_read(0, fd, 0, size, hob);
        drive_ring_post_close(fd);

        if (isFlag1 || (load_flags & HOB_LOAD_FLAG_STREAM_OPKG)) {
            HobFileHdr *hobCopy;
            hobOrig = hob;
            hobCopy = (HobFileHdr *)heap_alloc(hob->dataSize + 4, 0x10);
            hobSrc = hob;
            hob = hobCopy;
            c_memcpy(hob, hobOrig, hobOrig->dataSize + 4);
        }

        for (i = 0; i < hob->count; i++) {
            hob->entries[i].flags44 = HOB_MODEL_FLAG_SIMPLE;
            hob->entries[i].ref_count = 0;
            hob->entries[i].state_idx = 0;
            hob->entries[i].fx_type = (u8)((u32)(load_flags & HOB_LOAD_FLAG_TEX_ANIM_MASK) >> 8);

            F5_PTR_SET(hob->entries[i].bone_names, void, (void *)((u32)F5_PTR_GET(hob->entries[i].bone_names, void) + (u32)hob));
            tags = (HobTagEntry *)((u32)F5_PTR_GET(hob->entries[i].tags, HobTagEntry) + (u32)hob);
            F5_PTR_SET(hob->entries[i].tags, HobTagEntry, tags);
            for (j = 0; F5_PTR_GET(tags[j].ptr, void) != NULL; j++) {
                F5_PTR_SET(tags[j].ptr, void, (void *)((u32)F5_PTR_GET(tags[j].ptr, void) + (u32)hob));
            }

            F5_PTR_SET(hob->entries[i].hardpoints, void, (void *)((u32)F5_PTR_GET(hob->entries[i].hardpoints, void) + (u32)hob));
            F5_PTR_SET(hob->entries[i].clone_state64, void, (void *)((u32)F5_PTR_GET(hob->entries[i].clone_state64, void) + (u32)hob));
            if (F5_PTR_GET(hob->entries[i].root, HobTreeNode) != NULL) {
                F5_PTR_SET(hob->entries[i].root, HobTreeNode, (HobTreeNode *)((u32)F5_PTR_GET(hob->entries[i].root, HobTreeNode) + (u32)hob));
            }
            if (F5_PTR_GET(hob->entries[i].anim, HobAnimTable) != NULL) {
                at = (HobAnimTable *)((u32)F5_PTR_GET(hob->entries[i].anim, HobAnimTable) + (u32)hob);
                F5_PTR_SET(hob->entries[i].anim, HobAnimTable, at);
                for (j = 0; j < at->count0; j++) {
                    F5_PTR_SET(at->ptrs[j * 2], void, (void *)((u32)F5_PTR_GET(at->ptrs[j * 2], void) + (u32)hob));
                }
                if (at->count0 >= 2 || at->count2 >= 2) {
                    hob->entries[i].flags44 &= ~HOB_MODEL_FLAG_SIMPLE;
                }
                if (F5_PTR_GET(hob->entries[i].anim_extra, void) != NULL) {
                    F5_PTR_SET(hob->entries[i].anim_extra, void, (void *)((u32)F5_PTR_GET(hob->entries[i].anim_extra, void) + (u32)hob));
                    anim_bind_model_nodes(&hob->entries[i]);
                }
            }

            hob->entries[i].flags44 &= ~HOB_MODEL_FLAG_HAS_AUX;
            for (lodIdx = 0; lodIdx < 5; lodIdx++) {
                if (F5_PTR_GET(hob->entries[i].lods[lodIdx], HobLodList) != NULL) {
                    HobLodList *ll = (HobLodList *)((u32)F5_PTR_GET(hob->entries[i].lods[lodIdx], HobLodList) + (u32)hob);
                    k = 0;
                    j = 0;
                    F5_PTR_SET(hob->entries[i].lods[lodIdx], HobLodList, ll);
                    while (k < ll->groupCount) {
                            while (F5_PTR_GET(ll->objs[j], HobMeshObj) != NULL) {
                                F5_PTR_SET(ll->objs[j], HobMeshObj, (HobMeshObj *)((u32)F5_PTR_GET(ll->objs[j], HobMeshObj) + (u32)hob));
                                if (lodIdx > 0) {
                                    F5_PTR_SET(F5_PTR_GET(ll->objs[j], HobMeshObj)->next, struct HobMeshObj, NULL);
                                    hob_mesh_list_relocate(F5_PTR_GET(ll->objs[j], HobMeshObj), hob, hobSrc, matHandles, tags, (set_flags_high >> 2) & 1);
                                    if (color_scale != 0) {
                                        hob_mesh_scale_vertex_colors(F5_PTR_GET(ll->objs[j], HobMeshObj), color_scale);
                                    }
                                    if (set_flags != 0 || clear_flags != 0 || set_flags_high != 0 || clear_flags_high != 0) {
                                        hob_mesh_list_set_flags(F5_PTR_GET(ll->objs[j], HobMeshObj), set_flags, clear_flags, set_flags_high, clear_flags_high);
                                    }
                                }
                                if (F5_PTR_GET(ll->objs[j], HobMeshObj)->aux_ptr != 0) {
                                    hob->entries[i].flags44 |= HOB_MODEL_FLAG_HAS_AUX;
                                }
                                j++;
                            }
                            if (lodIdx == 4) {
                                break;
                            }
                            k++;
                            j++;
                    }
                }
            }

            for (lodIdx = 1; lodIdx < 4 && F5_PTR_GET(hob->entries[i].lods[lodIdx], HobLodList) != NULL; lodIdx++) {
            }
            hob->entries[i].lodCount = (u8)(lodIdx - 1);

            hob_node_tree_relocate(F5_PTR_GET(hob->entries[i].root, HobTreeNode), hob, hobSrc, matHandles, tags, (set_flags_high >> 2) & 1);
            if (set_flags != 0 || clear_flags != 0 || set_flags_high != 0 || clear_flags_high != 0) {
                hob_node_tree_set_flags(F5_PTR_GET(hob->entries[i].root, HobTreeNode), set_flags, clear_flags, set_flags_high, clear_flags_high);
            }
            if (color_scale != 0) {
                hob_node_tree_scale_colors(F5_PTR_GET(hob->entries[i].root, HobTreeNode), color_scale);
            }
            if (F5_PTR_GET(hob->entries[i].lods[1], HobLodList) != NULL) {
                hob_node_tree_set_flags(F5_PTR_GET(hob->entries[i].root, HobTreeNode), HOB_MESH_FLAG_HAS_LOD, 0, 0, 0);
            }
            if ((load_flags & HOB_LOAD_FLAG_TEX_ANIM_MASK) != 0) {
                tex_anim_shutdown_noop(&hob->entries[i], (u32)(load_flags & HOB_LOAD_FLAG_TEX_ANIM_MASK) >> 8);
            }
            hob_model_mark_glow_meshes(&hob->entries[i]);

            if (isFlag1) {
                HobTreeNode *tn = F5_PTR_GET(hob->entries[i].root, HobTreeNode);
                while (tn != NULL) {
                    if (F5_PTR_LOAD(F5_PTR_GET(tn->mesh_list_ptr, HobMeshObj *), HobMeshObj) != NULL) {
                        HobMeshObj *mo = F5_PTR_LOAD(F5_PTR_GET(tn->mesh_list_ptr, HobMeshObj *), HobMeshObj);
                        do {
                            s32 ti = 0;
                            while (F5_PTR_GET(tags[ti].ptr, void) != NULL && mo != F5_PTR_GET(tags[ti].ptr, void)) {
                                ti++;
                            }
                            if (F5_PTR_GET(tags[ti].ptr, void) == NULL) {
                                tpool_io_lock();
                                record_emit_driver(mo);
                                tpool_io_unlock();
                            }
                            mo = F5_PTR_GET(mo->next, struct HobMeshObj);
                        } while (mo != NULL);
                    }
                    if (tn->child != 0) {
                        hob_node_tree_emit_meshes(tn->child, tags);
                    }
                    tn = F5_PTR_GET(tn->next, struct HobTreeNode);
                }
                for (lodIdx = 1; lodIdx < 5; lodIdx++) {
                    HobLodList *ll = F5_PTR_GET(hob->entries[i].lods[lodIdx], HobLodList);
                    if (ll != NULL) {
                        k = 0;
                        j = 0;
                        if (ll->groupCount != 0) {
                            do {
                                while (F5_PTR_GET(ll->objs[j], HobMeshObj) != NULL) {
                                    tpool_io_lock();
                                    record_emit_driver(F5_PTR_GET(ll->objs[j], HobMeshObj));
                                    tpool_io_unlock();
                                    j++;
                                }
                                if (lodIdx == 4) {
                                    break;
                                }
                                k++;
                                j++;
                            } while (k < ll->groupCount);
                        }
                    }
                }
                hob->entries[i].ref_count = 1;
                hob->entries[i].flags44 |= HOB_MODEL_FLAG_RESIDENT;
            }

            k = 0;
            for (j = 0; j < 0x10 && hob->entries[i].name[j] != 0; j++) {
                k += hob->entries[i].name[j];
            }
            k %= 25;
            j = g_hob_hash_free_head;
            g_hob_hash_free_head = ((HobLoadHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[j].next;
            ((HobLoadHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[j].next = g_hob_hash_buckets[k];
            g_hob_hash_buckets[k] = j;
            F5_PTR_SET(((HobLoadHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[j].entry, HobModelEntry, &hob->entries[i]);
            if (i == 0) {
                F5_PTR_SET(((HobLoadHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[j].file, HobFileHdr, hob);
            } else {
                F5_PTR_SET(((HobLoadHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[j].file, HobFileHdr, NULL);
            }
            if (load_flags & HOB_LOAD_FLAG_STREAM_OPKG) {
                opkg_cache_register_model(F5_PTR_GET(((HobLoadHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[j].entry, HobModelEntry), pathBuf, hob, hobSrc, matHandles);
            }
        }

        if (isFlag1 || (load_flags & HOB_LOAD_FLAG_STREAM_OPKG)) {
            heap_free(hobOrig);
        }
        heap_free(matHandles);
    }
}

u8 *hob_model_find(u8 *model_name) {
    extern u16 g_hob_hash_buckets[];

    s32 i = 0;
    u8 *p = model_name;
    u16 idx;

    while (*p != 0) {
        i += *p++;
    }
    idx = g_hob_hash_buckets[i % 25];
    while (idx != INVALID_IDX_U16) {
        u8 *key = F5_PTR_GET(((HobFindHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].key, u8);
        for (i = 0; i < 16 && model_name[i] != 0 && model_name[i] == key[i]; i++) {
        }
        if (model_name[i] == key[i]) {
            break;
        }
        idx = ((HobFindHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].next;
    }
    if (idx != INVALID_IDX_U16) {
        return F5_PTR_GET(((HobFindHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].key, u8);
    }
    return NULL;
}

HobInst *hob_inst_create(u8 *model_name, HobModelDef *model_def) {
    extern u16 g_hob_hash_buckets[];

    HobBoneNode *nodes;
    HobSubNode *subCur;
    HobModelGeom *geom;
    HobInst *inst;
    F5_PTR_CELL(HobSubNode) *sub_ptr;
    s32 i;
    s32 k;

    if (model_def == NULL) {
        u8 *p = model_name;
        i = 0;
        while (*p != 0) {
            i += *p++;
        }
        k = g_hob_hash_buckets[i % 25];
        while (k != INVALID_IDX_U16) {
            u8 *name = F5_PTR_GET(((HobInstHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[k].def, struct HobModelDef)->name;
            i = 0;
            while (i < 16 && model_name[i] != 0 && model_name[i] == name[i]) {
                i++;
            }
            if (model_name[i] == name[i]) {
                break;
            }
            k = ((HobInstHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[k].next;
        }
        if (k == INVALID_IDX_U16) {
            return NULL;
        }
        do {
            model_def = F5_PTR_GET(((HobInstHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[k].def, struct HobModelDef);
        } while (0);
    }

    geom = F5_PTR_GET(model_def->geom, HobModelGeom);
    sub_ptr = F5_PTR_GET(model_def->subList, HobSubList)->entries;
    if ((model_def->flags & HOB_MODEL_FLAG_SIMPLE) && g_hob_inst_free_count != 0) {
        inst = (HobInst *)&F5_PTR_GET(g_hob_inst_pool, HobDestroyInst)[g_hob_inst_free_stack[--g_hob_inst_free_count]];
        inst->flags = HOB_INST_FLAG_POOLED;
        g_hob_pool_active_count++;
    } else {
        u32 a = geom->nodeCount * 0x44;
        u32 b = geom->subCount * 0x44 + 0x44;
        inst = (HobInst *)heap_alloc(a + b, 0);
        inst->flags = 0;
    }

    F5_PTR_SET(inst->dist_table, void, ((s32 *)k_hob_default_lod_dist_sq));
    model_def->refCount++;
    inst->lod = 0;
    inst->slot_id = 0;
    inst->anim_id = INVALID_IDX_U16;
    inst->sub_state = 0;
    inst->alpha = 0;
    F5_PTR_SET(inst->def, HobModelDef, model_def);

    nodes = inst->nodes;
    subCur = (HobSubNode *)(nodes + geom->nodeCount);
    for (k = 0; k < geom->subCount; k++) {
        HobSubNode *s = &subCur[k];
        s->flags = HOB_MESH_FLAG_EMISSIVE | HOB_MESH_FLAG_ACTIVE;
        s->render_flags = 0;
        F5_PTR_SET(s->render_state, void *, NULL);
        s->aux_flags = 0;
        s->alpha_val = 0xFF;
        s->color_b = 0xFF;
        s->color_g = 0xFF;
        s->color_r = 0xFF;
        node_pending_pair_clear(s);
    }

    for (i = 0; i < geom->nodeCount; i++) {
        u32 links = geom->entries[i].links;
        F5_PTR_SET(nodes[i].parent, struct HobBoneNode, (links & HOB_BONE_LINK_PARENT_MASK) ? &nodes[(links >> 24) - 1] : NULL);
        F5_PTR_SET(nodes[i].child, struct HobBoneNode, (links & HOB_BONE_LINK_CHILD_MASK) ? &nodes[((links >> 8) & HOB_BONE_LINK_IDX_MASK) - 1] : NULL);
        F5_PTR_SET(nodes[i].next, struct HobBoneNode, (links & HOB_BONE_LINK_NEXT_MASK) ? &nodes[(links & HOB_BONE_LINK_IDX_MASK) - 1] : NULL);
        F5_PTR_SET(nodes[i].subs_ref, void, &nodes[i].subs);
        c_memcpy(nodes[i].mat, F5_PTR_GET(geom->entries[i].data, HobBoneSrcData)->mat, 0x30);
        if (F5_PTR_GET(*sub_ptr, HobSubNode) != NULL) {
            F5_PTR_SET(nodes[i].subs, HobSubNode, subCur);
            do {
                HobSubNode *nextSub = NULL;
                HobSubNode *src;
                if (F5_PTR_GET(sub_ptr[1], HobSubNode) != NULL) {
                    nextSub = subCur + 1;
                }
                src = F5_PTR_GET(*sub_ptr++, HobSubNode);
                subCur->flags = HOB_MESH_FLAG_ACTIVE;
                subCur->render_flags = 0;
                subCur->flags = src->flags | HOB_MESH_FLAG_ACTIVE;
                F5_PTR_SET(subCur->next, struct HobSubNode, nextSub);
                F5_PTR_SET(subCur->src, struct HobSubNode, src);
                subCur->render_flags = src->render_flags;
                subCur++;
            } while (F5_PTR_GET(*sub_ptr, HobSubNode) != NULL);
        } else {
            F5_PTR_SET(nodes[i].subs, HobSubNode, NULL);
        }
        sub_ptr++;
    }

    if (model_def->fx_type != 0) {
        tex_anim_attach_model(model_def, inst, model_def->fx_type);
    }
    return inst;
}

HobCloneInst *hob_inst_create_cloned_mesh(u8 *model_name) {
    extern u16 g_hob_hash_buckets[];

    s32 i = 0;
    u8 *p = model_name;
    u16 idx;

    while (*p != 0) {
        i += *p++;
    }
    idx = g_hob_hash_buckets[i % 25];
    while (idx != INVALID_IDX_U16) {
        u8 *key = (u8 *)F5_PTR_GET(((HobCloneHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].key, HobCloneModelDef);
        for (i = 0; i < 16 && model_name[i] != 0 && model_name[i] == key[i]; i++) {
        }
        if (model_name[i] == key[i]) {
            break;
        }
        idx = ((HobCloneHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].next;
    }
    if (idx != INVALID_IDX_U16) {
        u8 *src = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((HobCloneHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].key, HobCloneModelDef)->lod0_list, void *), 1, u8);
        HobCloneInst *obj = heap_alloc(((s32 *)src)[-1] + 0x54, 0);
        u8 *dst = (u8 *)&obj->clone_next;
        HobFaceListNode *n;

        c_memcpy(dst, src, ((s32 *)src)[-1]);
        F5_PTR_SET(obj->def, HobCloneModelDef, F5_PTR_GET(((HobCloneHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].key, HobCloneModelDef));
        F5_PTR_SET(obj->dist_table, void, ((s32 *)k_hob_default_lod_dist_sq));
        obj->flags = HOB_INST_FLAG_CLONED_MESH | HOB_INST_FLAG_SIMPLE;
        obj->root_next = 0;
        obj->root_child = 0;
        obj->root_parent = 0;
        F5_PTR_SET(obj->subs_ptr_ref, void, &obj->aux_data);
        F5_PTR_SET(obj->aux_data, void, dst);
        obj->clone_next = 0;
        obj->clone_render_state = 0;
        obj->clone_aux_state = 0;
        obj->lod = 0;
        obj->slot_id = 0;
        n = (HobFaceListNode *)((u8 *)obj + ((s32)(F5_PTR_GET(obj->clone_mesh_list, u8) - src) + (s32)sizeof(HobClonePrefix)));
        F5_PTR_SET(obj->clone_mesh_list, u8, (u8 *)n);
        obj->clone_flags &= ~HOB_MESH_FLAG_DIRTY;
        F5_PTR_SET(n->ptr, u8, (u8 *)obj + ((s32)(F5_PTR_GET(n->ptr, u8) - src) + (s32)sizeof(HobClonePrefix)));
        node_pending_pair_clear(dst);
        if (F5_PTR_GET(obj->def, HobCloneModelDef)->fx_type != 0) {
            tex_anim_attach_model(F5_PTR_GET(obj->def, HobCloneModelDef), obj, F5_PTR_GET(obj->def, HobCloneModelDef)->fx_type);
        }
        return obj;
    }
    return NULL;
}

void hob_inst_tint_vertex_colors(HobTintInst *model_instance, HobRgba8 *rgba) {
    s32 scale_b;
    s32 scale_a;
    s32 scale_g;
    s32 scale_r;
    s32 face_count;
    u8 *src_face;
    u32 color_off;
    u32 stride;
    HobRgba8 *src_col;
    HobRgba8 *dst_col;
    HobColorMesh *dst_mesh;
    HobFaceHdr *dst_face;

    dst_mesh = F5_PTR_GET(F5_PTR_GET(model_instance->cloned_obj, HobColorObj)->meshes, HobColorMesh);
    dst_face = F5_PTR_GET(dst_mesh->faces, HobFaceHdr);
    face_count = dst_mesh->faceCount;
    scale_r = (rgba->r << 8) / 255;
    src_face = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(*F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(model_instance->def, HobTintModelDef)->root, HobTintTreeNode)->mesh_obj_ref, F5_PTR_CELL(HobColorObj)), HobColorObj)->meshes, HobColorMesh)->faces, u8);
    scale_g = (rgba->g << 8) / 255;
    scale_b = (rgba->b << 8) / 255;
    scale_a = (rgba->a << 8) / 255;
    if (face_count > 0) {
        do {
            color_off = (dst_face->hdr & HOB_FACE_HDR_COLOR_OFF_MASK) >> 10;
            src_col = (HobRgba8 *)(src_face + color_off);
            dst_col = (HobRgba8 *)((u8 *)dst_face + color_off);
            dst_col[0].r = (u8)((s32)(src_col[0].r * scale_r) >> 8);
            dst_col[0].g = (u8)((s32)(src_col[0].g * scale_g) >> 8);
            dst_col[0].b = (u8)((s32)(src_col[0].b * scale_b) >> 8);
            dst_col[0].a = (u8)((s32)(src_col[0].a * scale_a) >> 8);
            if (dst_face->flags & HOB_FACE_FLAG_VERTEX_COLOR) {
                dst_col[1].r = (u8)((s32)(src_col[1].r * scale_r) >> 8);
                dst_col[1].g = (u8)((s32)(src_col[1].g * scale_g) >> 8);
                dst_col[1].b = (u8)((s32)(src_col[1].b * scale_b) >> 8);
                dst_col[1].a = (u8)((s32)(src_col[1].a * scale_a) >> 8);
                dst_col[2].r = (u8)((s32)(src_col[2].r * scale_r) >> 8);
                dst_col[2].g = (u8)((s32)(src_col[2].g * scale_g) >> 8);
                dst_col[2].b = (u8)((s32)(src_col[2].b * scale_b) >> 8);
                dst_col[2].a = (u8)((s32)(src_col[2].a * scale_a) >> 8);
                if (dst_face->flags & HOB_FACE_FLAG_QUAD) {
                    dst_col[3].r = (u8)((s32)(src_col[0].r * scale_r) >> 8);
                    dst_col[3].g = (u8)((s32)(src_col[0].g * scale_g) >> 8);
                    dst_col[3].b = (u8)((s32)(src_col[0].b * scale_b) >> 8);
                    dst_col[3].a = (u8)((s32)(src_col[0].a * scale_a) >> 8);
                }
            }
            face_count -= 1;
            stride = (dst_face->hdr & HOB_FACE_HDR_STRIDE_MASK) >> 22;
            dst_face = (HobFaceHdr *)((u8 *)dst_face + stride);
            src_face += stride;
        } while (face_count > 0);
    }
}

void hob_inst_destroy(HobDestroyInst *model_instance) {

    HobDestroyModelDef *hdr = F5_PTR_GET(model_instance->def, HobDestroyModelDef);
    u16 flags;

    if (hdr->fx_type != 0) {
        tex_anim_detach_model(hdr, model_instance, hdr->fx_type);
    }
    if (!(model_instance->flags & (HOB_INST_FLAG_CLONED_MESH | HOB_INST_FLAG_NO_REFCOUNT)) && !(hdr->model_flags & (HOB_MODEL_FLAG_STREAMED | HOB_MODEL_FLAG_RESIDENT))) {
        hdr->ref_count--;
        if (hdr->ref_count == 0) {
            if (F5_PTR_GET(hdr->lods[0], HobChunkTable) != NULL) {
                s32 i = 0;
                do {
                    HobChunkTable *t = F5_PTR_GET(hdr->lods[i], HobChunkTable);
                    s32 cnt;
                    F5_PTR_CELL(HobChunkNode) *p = t->ptrs;
                    for (cnt = t->count; cnt > 0; cnt--) {
                        HobChunkNode *n = F5_PTR_GET(*p, HobChunkNode);
                        if (n != NULL) {
                            do {
                                if (n->flags & HOB_MESH_FLAG_RESIDENT) {
                                    desc_chunk_list_append(n);
                                    n->flags |= HOB_MESH_FLAG_DIRTY;
                                }
                                p++;
                                n = F5_PTR_GET(*p, HobChunkNode);
                            } while (n != NULL);
                        }
                        p++;
                    }
                    i++;
                } while (i < 4 && F5_PTR_GET(hdr->lods[i], HobChunkTable) != NULL);
            }
        }
    }
    if (model_instance->slot_id != 0) {
        g_hob_slot_free_stack[++g_hob_slot_free_top] = model_instance->slot_id;
    }
    flags = model_instance->flags;
    if (flags & HOB_INST_FLAG_TAGGED) {
        g_hob_tagged_inst_count--;
    }
    if (flags & HOB_INST_FLAG_EXTRA) {
        g_hob_extra_inst_count--;
    }
    if (flags & HOB_INST_FLAG_POOLED) {
        g_hob_inst_free_stack[g_hob_inst_free_count++] = ((u32)model_instance - (u32)((HobDestroyInst *)F5_PTR_GET(g_hob_inst_pool, void))) / 0x98U;
        g_hob_pool_active_count--;
    } else if (((model_instance->flags ^ HOB_INST_FLAG_SIMPLE) & HOB_INST_FLAG_SIMPLE) || (model_instance->flags & HOB_INST_FLAG_CLONED_MESH)) {
        heap_free(model_instance);
    }
}

void hob_model_evict_chunks(HobEvictInst *model_instance)
{
        extern u16 g_hob_hash_buckets[25];

    if (model_instance == ((void *) 0))
    {
        s32 i;
        for (i = 0; i < 25; i++)
        {
            u16 idx = g_hob_hash_buckets[i];
            while (idx != INVALID_IDX_U16)
            {
                HobEvictModelDef *obj = F5_PTR_GET(((HobEvictHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].obj, HobEvictModelDef);
                if (!(obj->model_flags & HOB_MODEL_FLAG_RESIDENT))
                {
                    s32 i;
                    for (i = 0; i < 4; i++)
                    {
                        if (F5_PTR_GET(obj->lists.arr[i], HobEvictList) == ((void *) 0))
                        {
                            break;
                        }
                        {
                            HobEvictList *list = F5_PTR_GET(obj->lists.arr[i], HobEvictList);
                            s32 count = list->count;
                            F5_PTR_CELL(HobEvictChunk) *p = list->ptrs;
                            while (count > 0)
                            {
                                HobEvictChunk *chunk;
                                while ((chunk = F5_PTR_GET(*p, HobEvictChunk)) != ((void *) 0))
                                {
                                    if (chunk->flags & HOB_MESH_FLAG_RESIDENT)
                                    {
                                        desc_chunk_list_append(chunk);
                                        chunk->flags |= HOB_MESH_FLAG_DIRTY;
                                    }
                                    p++;
                                }

                                p++;
                                count--;
                            }
                        }
                    }
                }
                idx = ((HobEvictHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].next;
            }

        }

    }
    else
    {
        HobEvictModelDef *obj = F5_PTR_GET(model_instance->obj, HobEvictModelDef);
        s32 i;
        for (i = 0; i < 4; i++)
        {
            if (F5_PTR_GET(obj->lists.arr[i], HobEvictList) == ((void *) 0))
            {
                break;
            }
            {
                HobEvictList *list = F5_PTR_GET(obj->lists.arr[i], HobEvictList);
                s32 count = list->count;
                F5_PTR_CELL(HobEvictChunk) *p = list->ptrs;
                while (count > 0)
                {
                    HobEvictChunk *chunk;
                    while ((chunk = F5_PTR_GET(*p, HobEvictChunk)) != ((void *) 0))
                    {
                        if (chunk->flags & HOB_MESH_FLAG_RESIDENT)
                        {
                            desc_chunk_list_append(chunk);
                            chunk->flags |= HOB_MESH_FLAG_DIRTY;
                        }
                        p++;
                    }

                    p++;
                    count--;
                }
            }
        }
    }
}

u8 *hob_model_find_simple(u8 *model_name) {
    extern u16 g_hob_hash_buckets[];

    s32 i = 0;
    u8 *p = model_name;
    u16 idx;

    while (*p != 0) {
        i += *p++;
    }
    idx = g_hob_hash_buckets[i % 25];
    while (idx != INVALID_IDX_U16) {
        u8 *key = F5_PTR_GET(((HobSimpleHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].key, u8);
        for (i = 0; i < 16 && model_name[i] != 0 && model_name[i] == key[i]; i++) {
        }
        if (model_name[i] == key[i]) {
            break;
        }
        idx = ((HobSimpleHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].next;
    }
    if (idx != INVALID_IDX_U16) {
        HobModelEntry *res = (HobModelEntry *)F5_PTR_GET(((HobSimpleHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].key, u8);
        if (res->flags44 & HOB_MODEL_FLAG_SIMPLE) {
            return res;
        }
    }
    return NULL;
}

s32 hob_inst_frustum_cull(HobViewportList *viewport, HobCullInst *model_instance, Vec3f *position, f32 cull_radius, f32 *out_distance) {
    s32 res = 0;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 dist2;
    s32 i;

    if (model_instance->slot_id != 0 && !(model_instance->flags & HOB_INST_FLAG_KEEP_SLOT)) {
        g_hob_slot_free_stack[++g_hob_slot_free_top] = model_instance->slot_id;
        model_instance->slot_id = 0;
    }
    if (position == NULL) {
        vx = model_instance->x;
        vy = model_instance->y;
        vz = model_instance->z;
    } else {
        vx = position->x;
        vy = position->y;
        vz = position->z;
    }
    for (i = 0; i < 2; i++) {
        HobFrustumCam *cam = F5_PTR_GET(viewport->items[i].cam, HobFrustumCam);
        if (cam == NULL) {
            break;
        }
        if (g_is_indoor_sector_level != 0) {
            if (world_sector_cull_hob(model_instance, position, cull_radius) == 0) {
                continue;
            }
        } else {
            if (cam->p0[0] * vx + cam->p0[1] * vy + cam->p0[2] * vz + cam->p0[3] + cull_radius < 0.0f) {
                continue;
            }
            if (cam->p0[0] * (cam->x - vx) + cam->p0[1] * (cam->y - vy) + cam->p0[2] * (cam->z - vz) + cull_radius < 0.0f) {
                continue;
            }
            if (cam->p1[0] * vx + cam->p1[1] * vy + cam->p1[2] * vz + cam->p1[3] + cull_radius < 0.0f) {
                continue;
            }
            if (cam->p2[0] * vx + cam->p2[1] * vy + cam->p2[2] * vz + cam->p2[3] + cull_radius < 0.0f) {
                continue;
            }
            if (cam->p3[0] * vx + cam->p3[1] * vy + cam->p3[2] * vz + cam->p3[3] + cull_radius < 0.0f) {
                continue;
            }
            if (cam->p4[0] * vx + cam->p4[1] * vy + cam->p4[2] * vz + cam->p4[3] + cull_radius < 0.0f) {
                continue;
            }
        }
        dist2 = (vx - cam->x) * (vx - cam->x) + (vy - cam->y) * (vy - cam->y) + (vz - cam->z) * (vz - cam->z);
        if (!(model_instance->flags & HOB_INST_FLAG_DIST_FADE) || !(dist2 > F5_PTR_GET(model_instance->dist_cfg, HobCullDistCfg)->max_dist_sq)) {
            res |= 1 << i;
        }
    }
    if (res != 0 && out_distance != NULL) {
        *out_distance = dist2;
    }
    return res;
}

s32 hob_sphere_frustum_cull(HobViewportList *viewport, f32 *center, f32 radius) {
    f32 x = center[0];
    f32 y = center[1];
    f32 z = center[2];
    s32 mask = 0;
    s32 i = 0;
    HobFrustumCam *cam = F5_PTR_GET(viewport->items[0].cam, HobFrustumCam);
    while (cam != NULL) {
        f32 nx = cam->p0[0];
        f32 ny = cam->p0[1];
        f32 nz = cam->p0[2];
        if (!((nx * x + ny * y + nz * z + cam->p0[3] + radius) < 0.0f) &&
            !((nx * (cam->x - x) + ny * (cam->y - y) + nz * (cam->z - z) + radius) < 0.0f) &&
            !((cam->p1[0] * x + cam->p1[1] * y + cam->p1[2] * z + cam->p1[3] + radius) < 0.0f) &&
            !((cam->p2[0] * x + cam->p2[1] * y + cam->p2[2] * z + cam->p2[3] + radius) < 0.0f) &&
            !((cam->p3[0] * x + cam->p3[1] * y + cam->p3[2] * z + cam->p3[3] + radius) < 0.0f) &&
            !((cam->p4[0] * x + cam->p4[1] * y + cam->p4[2] * z + cam->p4[3] + radius) < 0.0f)) {
            mask |= 1 << i;
        }
        i++;
        if (i >= 2) {
            break;
        }
        cam = F5_PTR_GET(viewport->items[i].cam, HobFrustumCam);
    }
    return mask;
}

static __inline__ void set_inst_lod(HobVisInst *inst, s32 lod) {
    HobVisModelDef *def;
    HobVisLodList *list;
    inst->lod = lod;
    def = F5_PTR_GET(inst->def, HobVisModelDef);
    list = F5_PTR_GET(def->lods[lod], HobVisLodList);
    if (list != NULL) {
        HobVisModelGeom *geom = F5_PTR_GET(def->geom, HobVisModelGeom);
        if (geom->subCount >= list->subCount) {
            if (!(inst->flags & HOB_INST_FLAG_WRECK_LOD)) {
                HobVisBoneNode *node = inst->nodes;
                F5_PTR_CELL(void) *p = list->entries;
                u16 nodeCount = geom->nodeCount;
                HobVisSubNode *sub = (HobVisSubNode *)&inst->nodes[nodeCount];
                s32 i = 0;
                if (nodeCount != 0) {
                    do {
                        if (F5_PTR_GET(*p, void) != NULL) {
                            F5_PTR_SET(node->subs, HobVisSubNode, sub);
                            do {
                                HobVisSubNode *next = NULL;
                                if (F5_PTR_GET(p[1], void) != NULL) {
                                    next = sub + 1;
                                }
                                F5_PTR_SET(sub->next, struct HobVisSubNode, next);
                                sub->src = F5_PTR_ADDR(F5_PTR_GET(*p, void));
                                p++;
                                sub++;
                            } while (F5_PTR_GET(*p, void) != NULL);
                        } else {
                            F5_PTR_SET(node->subs, HobVisSubNode, NULL);
                        }
                        i++;
                        node++;
                        p++;
                    } while (i < nodeCount);
                    inst->lod = lod;
                }
            }
        }
    }
}

static __inline__ void set_inst_alpha(HobVisInst *inst, u8 alpha) {
    if (alpha != inst->alpha) {
        if (inst->alpha < alpha) {
            if ((alpha - inst->alpha) > 0x30) {
                alpha = inst->alpha + 0x30;
            }
        }
        inst->alpha = alpha;
        {
            s32 orMask = HOB_RENDER_FLAG_ALPHA_DIRTY;
            s32 andMask = ~HOB_RENDER_FLAG_ALPHA_DIRTY;
            s32 count;
            HobVisBoneNode *node;
            if (alpha == HOB_ALPHA_OPAQUE) {
                andMask = ~(HOB_RENDER_FLAG_ALPHA_DIRTY | HOB_RENDER_FLAG_TRANSLUCENT);
            } else {
                orMask = HOB_RENDER_FLAG_ALPHA_DIRTY | HOB_RENDER_FLAG_TRANSLUCENT;
            }
            count = F5_PTR_GET(F5_PTR_GET(inst->def, HobVisModelDef)->geom, HobVisModelGeom)->nodeCount;
            node = inst->nodes;
            while (count > 0) {
                HobVisSubNode *sub = F5_PTR_GET(node->subs, HobVisSubNode);
                while (sub != NULL) {
                    sub->alpha = alpha;
                    sub->render_flags = (sub->render_flags & andMask) | orMask;
                    sub = F5_PTR_GET(sub->next, struct HobVisSubNode);
                }
                count--;
                node++;
            }
        }
    }
}

s32 hob_inst_submit_visible(void *viewport, HobVisInst *model_instance, u32 position, f32 cull_radius, s32 draw_layer) {
    f32 dist;
    s32 vis = hob_inst_frustum_cull(viewport, model_instance, position, cull_radius, &dist);

    if (vis == 0) {
        return 0;
    }

    {
        s32 lodCount = F5_PTR_GET(model_instance->def, HobVisModelDef)->lodCount;
        if (lodCount > 0) {
            s32 lod = 0;
            f32 *dists = F5_PTR_GET(model_instance->distTable, f32);
            while (lod < lodCount && !(*dists > dist)) {
                lod++;
                dists++;
            }
            if (lod != model_instance->lod) {
                set_inst_lod(model_instance, lod);
            }
        }
    }

    if (model_instance->flags & HOB_INST_FLAG_DIST_FADE) {
        f32 *dists = F5_PTR_GET(model_instance->distTable, f32);
        f32 fadeEnd = dists[4];
        f32 fadeStart = dists[3];
        u8 newAlpha;
        if (dist > fadeEnd) {
            newAlpha = 0;
        } else if (dist < fadeStart) {
            newAlpha = 0xFF;
        } else {
            newAlpha = (u8)(~(u32)(((dist - fadeStart) * 255.0f) / (fadeEnd - fadeStart)));
        }
        set_inst_alpha(model_instance, newAlpha);
    }

    hob_inst_enqueue_draw(viewport, model_instance, vis, draw_layer);
    return 1;
}

static __inline__ void set_scaled_inst_lod(HobScaledInst *inst, s32 lod) {
    HobScaledModelDef *def;
    HobScaledLodList *list;
    inst->lod = lod;
    def = F5_PTR_GET(inst->def, HobScaledModelDef);
    list = F5_PTR_GET(def->lods[lod], HobScaledLodList);
    if (list != NULL) {
        HobScaledModelGeom *geom = F5_PTR_GET(def->geom, HobScaledModelGeom);
        if (geom->subCount >= list->subCount) {
            if (!(inst->flags & HOB_INST_FLAG_WRECK_LOD)) {
                HobScaledBoneNode *node = inst->nodes;
                F5_PTR_CELL(void) *p = list->entries;
                u16 nodeCount = geom->nodeCount;
                HobScaledSubNode *sub = (HobScaledSubNode *)&inst->nodes[nodeCount];
                s32 i = 0;
                if (nodeCount != 0) {
                    do {
                        if (F5_PTR_GET(*p, void) != NULL) {
                            F5_PTR_SET(node->subs, HobScaledSubNode, sub);
                            do {
                                HobScaledSubNode *next = NULL;
                                if (F5_PTR_GET(p[1], void) != NULL) {
                                    next = sub + 1;
                                }
                                F5_PTR_SET(sub->next, struct HobScaledSubNode, next);
                                sub->src = F5_PTR_ADDR(F5_PTR_GET(*p, void));
                                p++;
                                sub++;
                            } while (F5_PTR_GET(*p, void) != NULL);
                        } else {
                            F5_PTR_SET(node->subs, HobScaledSubNode, NULL);
                        }
                        i++;
                        node++;
                        p++;
                    } while (i < nodeCount);
                    inst->lod = lod;
                }
            }
        }
    }
}

static __inline__ void set_scaled_inst_alpha(HobScaledInst *inst, u8 alpha) {
    if (alpha != inst->alpha) {
        if (inst->alpha < alpha) {
            if ((alpha - inst->alpha) > 0x30) {
                alpha = inst->alpha + 0x30;
            }
        }
        inst->alpha = alpha;
        {
            s32 orMask = HOB_RENDER_FLAG_ALPHA_DIRTY;
            s32 andMask = ~HOB_RENDER_FLAG_ALPHA_DIRTY;
            s32 count;
            HobScaledBoneNode *node;
            if (alpha == HOB_ALPHA_OPAQUE) {
                andMask = ~(HOB_RENDER_FLAG_ALPHA_DIRTY | HOB_RENDER_FLAG_TRANSLUCENT);
            } else {
                orMask = HOB_RENDER_FLAG_ALPHA_DIRTY | HOB_RENDER_FLAG_TRANSLUCENT;
            }
            count = F5_PTR_GET(F5_PTR_GET(inst->def, HobScaledModelDef)->geom, HobScaledModelGeom)->nodeCount;
            node = inst->nodes;
            while (count > 0) {
                HobScaledSubNode *sub = F5_PTR_GET(node->subs, HobScaledSubNode);
                while (sub != NULL) {
                    sub->alpha = alpha;
                    sub->render_flags = (sub->render_flags & andMask) | orMask;
                    sub = F5_PTR_GET(sub->next, struct HobScaledSubNode);
                }
                count--;
                node++;
            }
        }
    }
}

s32 hob_inst_submit_scaled_visible(void *viewport, HobScaledInst *model_instance, u32 pose, f32 scale, f32 scale_limit, s32 draw_layer) {
    f32 dist;
    s32 vis = hob_inst_frustum_cull(viewport, model_instance, pose, F5_PTR_GET(model_instance->def, HobScaledModelDef)->scale * (scale + scale_limit), &dist);
    f32 t;

    if (vis == 0) {
        return 0;
    }

    {
        s32 lodCount = F5_PTR_GET(model_instance->def, HobScaledModelDef)->lodCount;
        if (lodCount > 0) {
            s32 lod = 0;
            f32 *dists = F5_PTR_GET(model_instance->distTable, f32);
            while (lod < lodCount && !(*dists > dist)) {
                lod++;
                dists++;
            }
            if (lod != model_instance->lod) {
                set_scaled_inst_lod(model_instance, lod);
            }
        }
    }

    if (model_instance->flags & HOB_INST_FLAG_DIST_FADE) {
        f32 *dists = F5_PTR_GET(model_instance->distTable, f32);
        f32 fadeEnd = dists[4];
        f32 fadeStart = dists[3];
        u8 newAlpha;
        if (dist > fadeEnd) {
            newAlpha = 0;
        } else if (dist < fadeStart) {
            newAlpha = 0xFF;
        } else {
            newAlpha = (u8)(~(u32)(((dist - fadeStart) * 255.0f) / (fadeEnd - fadeStart)));
        }
        set_scaled_inst_alpha(model_instance, newAlpha);
    }

    t = sqrtf(dist);
    t /= 500.0f;
    if (t > 1.0f) {
        t = scale_limit;
    } else {
        t = t * scale_limit;
    }
    pose_to_mtx34_scaled(model_instance->nodes[0].mat, pose, scale + t);
    hob_inst_enqueue_draw(viewport, model_instance, vis, draw_layer);
    return 1;
}

s32 hob_inst_get_hardpoint(HobHpInst *model_instance, u8 *hardpoint_name, s32 hardpoint_index, HardpointData *out_hardpoint, Mtx3x4 *out_matrix, s32 use_matrix) {

    HardpointEntry *p = (HardpointEntry *)F5_PTR_GET(F5_PTR_GET(model_instance->model, HobHpModelDef)->hardpoints, u8);
    Mtx3x4 chain_mtx[2];
    s32 i;

    while (p->name[0] != 0) {
        u8 count = p->count;
        for (i = 0; i < 6; i++) {
            if (p->name[i] != hardpoint_name[i] || p->name[i] == 0) {
                break;
            }
        }
        if (p->name[i] == hardpoint_name[i] && p->name[i] == 0) {
            HardpointData *hp;
            Mtx3x4 *mtx;

            hp = (HardpointData *)((EntryHdr *)((hardpoint_index < count) ? ((HardpointData *)p + hardpoint_index) : ((HardpointData *)p + (u32)(count - 1))) + 1);

            if (out_matrix != NULL && use_matrix != 0) {
                mtx = out_matrix;
            } else {
                HobHpBone *bone = &model_instance->bones[p->boneIdx];
                if (F5_PTR_GET(bone->parent, struct HobHpBone) == NULL) {
                    if (out_matrix != NULL) {
                        mtx = out_matrix;
                        c_memcpy(mtx, &bone->mtx, 0x30);
                    } else {
                        mtx = &bone->mtx;
                    }
                } else {
                    Mtx3x4 *src = &bone->mtx;
                    bone = F5_PTR_GET(bone->parent, struct HobHpBone);
                    do {
                        if (F5_PTR_GET(bone->parent, struct HobHpBone) != NULL || out_matrix == NULL) {
                            i++;
                            mtx = &chain_mtx[i & 1];
                        } else {
                            mtx = out_matrix;
                        }
                        mtx34_mul(&bone->mtx, src, mtx);
                        src = mtx;
                        bone = F5_PTR_GET(bone->parent, struct HobHpBone);
                    } while (bone != NULL);
                }
            }

            mtx34_transform_point(mtx, &hp->pos, &out_hardpoint->pos);
            mtx34_rotate_vec3(mtx, &hp->dir1, &out_hardpoint->dir1);
            vec3_normalize(&out_hardpoint->dir1);
            mtx34_rotate_vec3(mtx, &hp->dir2, &out_hardpoint->dir2);
            vec3_normalize(&out_hardpoint->dir2);
            return 1;
        }
        p = (HardpointEntry *)((EntryHdr *)((HardpointData *)p + count) + 1);
    }
    return 0;
}

s32 hob_inst_get_hardpoint_indexed(HobHpIdxInst *model_instance, u8 *hardpoint_name, s32 hardpoint_index, s32 *index_ptr, HardpointData *out_hardpoint, Mtx3x4 *out_matrix, s32 use_matrix) {

    HardpointEntry *p = (HardpointEntry *)F5_PTR_GET(F5_PTR_GET(model_instance->model, HobHpIdxModelDef)->hardpoints, u8);
    Mtx3x4 chain_mtx[2];
    s32 i;
    s32 idx = 0;
    u8 count;

    if (hardpoint_name == NULL) {
        idx = *index_ptr;
        count = p->count;
        if (idx > 0) {
            do {
                p = (HardpointEntry *)((EntryHdr *)((HardpointData *)p + p->count) + 1);
                idx--;
            } while (idx > 0);
            count = p->count;
        }
        goto found;
    }

    while (p->name[0] != 0) {
        count = p->count;
        for (i = 0; i < 6; i++) {
            if (p->name[i] != hardpoint_name[i] || p->name[i] == 0) {
                break;
            }
        }
        if (p->name[i] == hardpoint_name[i] && p->name[i] == 0) {
            HardpointData *hp;
            Mtx3x4 *mtx;

        found:
            hp = (HardpointData *)((EntryHdr *)((hardpoint_index < count) ? ((HardpointData *)p + hardpoint_index) : ((HardpointData *)p + (u32)(count - 1))) + 1);

            if (out_matrix != NULL && use_matrix != 0) {
                mtx = out_matrix;
            } else {
                HobHpIdxBone *bone = &model_instance->bones[p->boneIdx];
                if (F5_PTR_GET(bone->parent, struct HobHpIdxBone) == NULL) {
                    if (out_matrix != NULL) {
                        mtx = out_matrix;
                        c_memcpy(mtx, &bone->mtx, 0x30);
                    } else {
                        mtx = &bone->mtx;
                    }
                } else {
                    Mtx3x4 *src = &bone->mtx;
                    bone = F5_PTR_GET(bone->parent, struct HobHpIdxBone);
                    do {
                        if (F5_PTR_GET(bone->parent, struct HobHpIdxBone) != NULL || out_matrix == NULL) {
                            i++;
                            mtx = &chain_mtx[i & 1];
                        } else {
                            mtx = out_matrix;
                        }
                        mtx34_mul(&bone->mtx, src, mtx);
                        src = mtx;
                        bone = F5_PTR_GET(bone->parent, struct HobHpIdxBone);
                    } while (bone != NULL);
                }
            }

            mtx34_transform_point(mtx, &hp->pos, &out_hardpoint->pos);
            mtx34_rotate_vec3(mtx, &hp->dir1, &out_hardpoint->dir1);
            vec3_normalize(&out_hardpoint->dir1);
            mtx34_rotate_vec3(mtx, &hp->dir2, &out_hardpoint->dir2);
            vec3_normalize(&out_hardpoint->dir2);
            if (hardpoint_name != NULL) {
                *index_ptr = idx;
            }
            return 1;
        }
        p = (HardpointEntry *)((EntryHdr *)((HardpointData *)p + count) + 1);
        idx++;
    }
    return 0;
}

void hob_mesh_list_relocate(HobRelocMeshObj *mesh_node, s32 source_base, s32 mesh_base, u16 *material_handles, HobRelocTagEntry *tags, s32 set_flags) {

    HobRelocMeshObj *node = mesh_node;

    if (node != NULL) {
        s32 base = mesh_base;
        do {
            s32 i = 0;
            s32 delta = (s32)node - source_base;
            while (F5_PTR_GET(tags[i].node, HobRelocMeshObj) != NULL) {
                if (node == F5_PTR_GET(tags[i].node, HobRelocMeshObj)) {
                    base = source_base;
                    break;
                }
                i++;
            }
            ((s32 *)node)[-1] -= delta;
            node_pending_pair_clear(node);
            node->flags8 |= HOB_MESH_FLAG_EMISSIVE | HOB_MESH_FLAG_DIRTY;
            node->flagsC &= ~HOB_RENDER_FLAG_RELOC_CLEAR;
            if (F5_PTR_GET(node->next, struct HobRelocMeshObj) != NULL) {
                F5_PTR_SET(node->next, struct HobRelocMeshObj, (HobRelocMeshObj *)((s32)F5_PTR_GET(node->next, struct HobRelocMeshObj) + source_base));
            }
            if (F5_PTR_GET(node->mesh, HobRelocMesh) != NULL) {
                HobRelocMesh *mesh;
                F5_PTR_SET(node->mesh, HobRelocMesh, (HobRelocMesh *)((s32)F5_PTR_GET(node->mesh, HobRelocMesh) + base));
                mesh = F5_PTR_GET(node->mesh, HobRelocMesh);
                while (mesh != NULL) {
                    if (F5_PTR_GET(mesh->next, struct HobRelocMesh) != NULL) {
                        F5_PTR_SET(mesh->next, struct HobRelocMesh, (HobRelocMesh *)((s32)F5_PTR_GET(mesh->next, struct HobRelocMesh) + base));
                    }
                    if (mesh->aux_ptr != 0) {
                        mesh->aux_ptr += base;
                    }
                    if (F5_PTR_GET(mesh->faces, u8) != NULL && material_handles != NULL) {
                        u8 *p;
                        u32 j;
                        F5_PTR_SET(mesh->faces, u8, F5_PTR_GET(mesh->faces, u8) + base);
                        p = F5_PTR_GET(mesh->faces, u8);
                        for (j = 0; j < mesh->face_count; j++) {
                            SubPoly *sp = (SubPoly *)p;
                            switch (sp->mat_word & HOB_MAT_ENVMAP_MASK) {
                            case HOB_ENVMAP_CHROME:
                                sp->mat_word = (g_envmap_chrome_tex == INVALID_IDX_U16) ? F5_PACK_MAT_ONLY(material_handles[sp->mat_word >> 16]) : F5_PACK_MAT_ONLY(g_envmap_chrome_tex);
                                break;
                            case HOB_ENVMAP_LEVEL:
                                sp->mat_word = (g_envmap_level_tex == INVALID_IDX_U16) ? F5_PACK_MAT_ONLY(material_handles[sp->mat_word >> 16]) : F5_PACK_MAT_ONLY(g_envmap_level_tex);
                                break;
                            default:
                                sp->mat_word = F5_PACK_MAT_ONLY(material_handles[sp->mat_word >> 16]);
                                break;
                            }
                            if (set_flags != 0) {
                                sp->poly_flags |= HOB_FACE_FLAG_RELOC_OPT;
                            }
                            p += (sp->poly_hdr & HOB_FACE_HDR_STRIDE_MASK) >> 22;
                        }
                    }
                    mesh = F5_PTR_GET(mesh->next, struct HobRelocMesh);
                }
            }
            if (node->extra_data != 0) {
                node->extra_data += base;
            }
            if (node->aux_ptr != 0) {
                node->aux_ptr += base;
            }
            node = F5_PTR_GET(node->next, struct HobRelocMeshObj);
            base = mesh_base;
        } while (node != NULL);
    }
}

void hob_node_tree_relocate(HobRelocTreeNode *tree_node, u32 source_base, u32 mesh_base, u32 material_handles, u32 tags, s32 set_flags) {
    HobRelocTreeNode *node = tree_node;

    while (node != NULL) {
        if (F5_PTR_GET(node->next, struct HobRelocTreeNode) != NULL) {
            F5_PTR_SET(node->next, struct HobRelocTreeNode, (HobRelocTreeNode *)((u32)F5_PTR_GET(node->next, struct HobRelocTreeNode) + source_base));
        }
        if (node->parent != 0) {
            node->parent += source_base;
        }
        if (F5_PTR_GET(node->child, struct HobRelocTreeNode) != NULL) {
            F5_PTR_SET(node->child, struct HobRelocTreeNode, (HobRelocTreeNode *)((u32)F5_PTR_GET(node->child, struct HobRelocTreeNode) + source_base));
        }
        if (node->mesh_list_ref != 0) {
            node->mesh_list_ref += source_base;
        }
        if (node->mesh_list != 0) {
            node->mesh_list += source_base;
            hob_mesh_list_relocate(node->mesh_list, source_base, mesh_base, material_handles, tags, set_flags);
        }
        if (F5_PTR_GET(node->child, struct HobRelocTreeNode) != NULL) {
            hob_node_tree_relocate(F5_PTR_GET(node->child, struct HobRelocTreeNode), source_base, mesh_base, material_handles, tags, set_flags);
        }

        matrix_identity_init(node->mtx);

        if (node->flags & HOB_XFORM_FLAG_PIVOT) {
            vec3_add_inplace(node->mtx, -node->pivotX, -node->pivotY, -node->pivotZ);
        }
        if (node->flags & HOB_XFORM_FLAG_SCALE) {
            matrix_scale_mul(node->mtx, node->scaleX, node->scaleY, node->scaleZ);
        }
        if (node->flags & HOB_XFORM_FLAG_ROT) {
            mtx34_apply_quat(node->mtx, node->quat);
        }

        if ((node->flags & (HOB_XFORM_FLAG_POS | HOB_XFORM_FLAG_PIVOT)) == (HOB_XFORM_FLAG_POS | HOB_XFORM_FLAG_PIVOT)) {
            if (node->posX < 0.00001f && node->posX > -0.00001f) {
                node->posX = 0.0f;
            }
            if (node->posY < 0.00001f && node->posY > -0.00001f) {
                node->posY = 0.0f;
            }
            if (node->posZ < 0.00001f && node->posZ > -0.00001f) {
                node->posZ = 0.0f;
            }
            vec3_add_inplace(node->mtx, node->posX + node->pivotX, node->posY + node->pivotY, node->posZ + node->pivotZ);
        } else if ((node->flags & (HOB_XFORM_FLAG_POS | HOB_XFORM_FLAG_PIVOT)) == HOB_XFORM_FLAG_POS) {
            vec3_add_inplace(node->mtx, node->posX, node->posY, node->posZ);
        } else if (node->flags & HOB_XFORM_FLAG_PIVOT) {
            vec3_add_inplace(node->mtx, node->pivotX, node->pivotY, node->pivotZ);
        }

        node = F5_PTR_GET(node->next, struct HobRelocTreeNode);
    }
}

static __inline__ u8 scale_u8(u8 c, f32 s) {
    f32 v = (f32)c * s;
    if (v < 0.0f) {
        return 0;
    }
    if (v >= 256.0f) {
        return 0xFF;
    }
    return (u8)(u32)v;
}

void hob_mesh_scale_vertex_colors(HobColorObj *color_obj, HobColorScale *color_scale) {
    while (color_obj != NULL) {
        if (F5_PTR_GET(color_obj->meshes, HobColorMesh) != NULL) {
            HobColorMesh *mesh = F5_PTR_GET(color_obj->meshes, HobColorMesh);
            do {
                if (F5_PTR_GET(mesh->faces, HobFaceHdr) != NULL) {
                    HobFaceHdr *face = F5_PTR_GET(mesh->faces, HobFaceHdr);
                    u32 i;
                    for (i = 0; i < mesh->faceCount; i++) {
                        u8 *col = (u8 *)face + ((face->hdr >> 10) & HOB_FACE_OFF_MASK);
                        if (face->flags & HOB_FACE_FLAG_VERTEX_COLOR) {
                            col[0] = scale_u8(col[0], color_scale->r);
                            col[1] = scale_u8(col[1], color_scale->g);
                            col[2] = scale_u8(col[2], color_scale->b);
                            col[4] = scale_u8(col[4], color_scale->r);
                            col[5] = scale_u8(col[5], color_scale->g);
                            col[6] = scale_u8(col[6], color_scale->b);
                            col[8] = scale_u8(col[8], color_scale->r);
                            col[9] = scale_u8(col[9], color_scale->g);
                            col[10] = scale_u8(col[10], color_scale->b);
                            if (face->flags & HOB_FACE_FLAG_QUAD) {
                                col[12] = scale_u8(col[12], color_scale->r);
                                col[13] = scale_u8(col[13], color_scale->g);
                                col[14] = scale_u8(col[14], color_scale->b);
                            }
                        } else {
                            col[0] = scale_u8(col[0], color_scale->r);
                            col[1] = scale_u8(col[1], color_scale->g);
                            col[2] = scale_u8(col[2], color_scale->b);
                        }
                        face = (HobFaceHdr *)((u8 *)face + ((face->hdr >> 22) & HOB_FACE_OFF_MASK));
                    }
                }
                mesh = F5_PTR_GET(mesh->next, struct HobColorMesh);
            } while (mesh != NULL);
        }
        color_obj = F5_PTR_GET(color_obj->next, struct HobColorObj);
    }
}

void hob_model_mark_glow_meshes(HobGlowModelDef *model_def) {
    HobGlowTagEntry *entry;
    s32 idx;
    u32 group;
    u32 lod;
    HobGlowNodeList *list;

    for (entry = F5_PTR_GET(model_def->entries, HobGlowTagEntry); F5_PTR_GET(entry->node, HobGlowMeshNode) != NULL; entry++) {
#ifdef PC_PORT
        /* PC_PORT: HOB tag entries store raw ASCII bytes ("eng_a", "glw_a", ...) at +0x04..+0x0A
         * followed by u8 node_idx at +0x0B (left unswapped by pc_asset_endian.c so string lookups
         * and node_idx stay intact). On big-endian N64, loading +0x04 as u32 places the first 3
         * ASCII bytes in bits 31..8 (0x656E6700 / 0x676C7700); on little-endian x86-64, byte-swap
         * entry->tag with F5_BE_BYTES32() before masking against the big-endian prefix constants. */
        u32 tag = F5_BE_BYTES32(entry->tag) & ~HOB_TAG_SUFFIX_MASK;
#else
        u32 tag = entry->tag & ~HOB_TAG_SUFFIX_MASK;
#endif
        if (tag == HOB_TAG_ENGINE_PREFIX || tag == HOB_TAG_GLOW_PREFIX) {
            idx = 0;
            list = F5_PTR_GET(model_def->lists[0], HobGlowNodeList);
            group = 0;
            while (group < list->count) {
                while (F5_PTR_GET(list->nodes[idx], HobGlowMeshNode) != NULL && F5_PTR_GET(list->nodes[idx], HobGlowMeshNode) != F5_PTR_GET(entry->node, HobGlowMeshNode)) {
                    idx++;
                }
                if (F5_PTR_GET(list->nodes[idx], HobGlowMeshNode) == F5_PTR_GET(entry->node, HobGlowMeshNode)) {
                    F5_PTR_GET(list->nodes[idx], HobGlowMeshNode)->flags |= HOB_MESH_FLAG_EMISSIVE;
                    for (lod = 1; lod < 4; lod++) {
                        list = F5_PTR_GET(model_def->lists[lod], HobGlowNodeList);
                        if (list != NULL && F5_PTR_GET(list->nodes[idx], HobGlowMeshNode) != NULL) {
                            F5_PTR_GET(list->nodes[idx], HobGlowMeshNode)->flags |= HOB_MESH_FLAG_EMISSIVE;
                        }
                    }
                    break;
                }
                group++;
                idx++;
            }
        }
    }
}

void hob_tex_sample_2x2_rgb(u16 *out, u8 *img, s32 stride, f32 u, f32 v) {
    s32 x0 = (s32)(u + 0.0f);
    s32 y0 = (s32)(v + 0.0f) * stride;
    s32 x1 = (s32)(u + 0.5f);
    s32 y1 = (s32)(v + 0.5f) * stride;
    u8 *p00 = img + (x0 + y0) * 3;
    u8 *p10;
    u8 *p01;
    u8 *p11;
    out[0] = p00[0];
    out[1] = p00[1];
    out[2] = p00[2];
    p10 = img + (x1 + y0) * 3;
    out[0] += p10[0];
    out[1] += p10[1];
    out[2] += p10[2];
    p01 = img + (x0 + y1) * 3;
    out[0] += p01[0];
    out[1] += p01[1];
    out[2] += p01[2];
    p11 = img + (x1 + y1) * 3;
    out[0] += p11[0];
    out[1] += p11[1];
    out[2] += p11[2];
    out[0] = (out[0] + 2) >> 2;
    out[1] = (out[1] + 2) >> 2;
    out[2] = (out[2] + 2) >> 2;
}

#define STORE_CLAMPED(dst, idx, px)                                \
    {                                                              \
        (dst)[(idx)++] = ((px).r < 0xFF) ? (u8)(px).r : 0xFF;      \
        (dst)[(idx)++] = ((px).g < 0xFF) ? (u8)(px).g : 0xFF;      \
        (dst)[(idx)++] = ((px).b < 0xFF) ? (u8)(px).b : 0xFF;      \
    }
s32 hob_tex_downsample_half(HobRgbTex *texture) {

    HobRgbPixelBuf px;
    s32 w16 = (s32)texture->width << 16;
    s32 w = w16 >> 16;
    s32 h16 = (s32)texture->height << 16;
    s32 h = h16 >> 16;
    s32 newW;
    s32 newH;

    if (w < 3 && h < 3) {
        return 0;
    }
    if ((texture->flags & F5_TEX_FMT_MASK) != HOB_TEX_FMT_RGB24) {
        return 0;
    }

    if (texture->flags >= 0) {
        s32 size;
        u8 *dst;
        void *src_copy;
        f32 stepX;
        s32 stepY;
        s32 idx;
        s32 x, y;
        s32 cx, cy;
        f32 zero;

        newW = w16 >> 17;
        newH = h16 >> 17;
        size = w * h * 3;
        dst = F5_PTR_GET(texture->data, u8);
        src_copy = heap_alloc(size, 0);

        c_memcpy(src_copy, dst, size);
        stepX = (f32)(w - 2) / (f32)(newW - 2);
        stepY = (s32)((f32)(h - 2) / (f32)(newH - 2));

        zero = 0.0f;
        hob_tex_sample_2x2_rgb(&px, src_copy, w, zero, zero);
        idx = 0;
        dst[idx++] = (u8)px.r;
        dst[idx++] = (u8)px.g;
        dst[idx++] = (u8)px.b;

        x = 1;
        for (cx = 1; cx < newW - 1; cx++) {
            hob_tex_sample_2x2_rgb(&px, src_copy, w, (f32)x, 0.0f);
            STORE_CLAMPED(dst, idx, px);
            x += (s32)stepX;
        }

        hob_tex_sample_2x2_rgb(&px, src_copy, w, (f32)(w - 1), 0.0f);
        dst[idx++] = (u8)px.r;
        dst[idx++] = (u8)px.g;
        dst[idx++] = (u8)px.b;

        y = 1;
        for (cy = 1; cy < newH - 1; cy++) {
            f32 fy = (f32)y;
            hob_tex_sample_2x2_rgb(&px, src_copy, w, 0.0f, fy);
            STORE_CLAMPED(dst, idx, px);

            x = 1;
            for (cx = 1; cx < newW - 1; cx++) {
                hob_tex_sample_2x2_rgb(&px, src_copy, w, (f32)x, fy);
                STORE_CLAMPED(dst, idx, px);
                x += (s32)stepX;
            }

            hob_tex_sample_2x2_rgb(&px, src_copy, w, (f32)w - 1.0f, fy);
            STORE_CLAMPED(dst, idx, px);
            y += stepY;
        }

        hob_tex_sample_2x2_rgb(&px, src_copy, w, 0.0f, (f32)(h - 1));
        dst[idx++] = (u8)px.r;
        dst[idx++] = (u8)px.g;
        dst[idx++] = (u8)px.b;

        x = 1;
        for (cx = 1; cx < newW - 1; cx++) {
            hob_tex_sample_2x2_rgb(&px, src_copy, w, (f32)x, (f32)(h - 1));
            STORE_CLAMPED(dst, idx, px);
            x += (s32)stepX;
        }

        hob_tex_sample_2x2_rgb(&px, src_copy, w, (f32)(w - 1), (f32)(h - 1));
        dst[idx++] = (u8)px.r;
        dst[idx++] = (u8)px.g;
        dst[idx++] = (u8)px.b;

        heap_free(src_copy);
    }

    texture->width = newW;
    texture->height = newH;
    return 1;
}

void hob_model_shutdown(void) {
    extern u16 g_hob_hash_buckets[];

    s32 i;
    opkg_cache_shutdown();
    for (i = 0; i < 25; i++) {
        u16 idx;
        while ((idx = g_hob_hash_buckets[i]) != INVALID_IDX_U16) {
            if (F5_PTR_GET(((HobHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].val, void) != NULL) {
                heap_free(F5_PTR_GET(((HobHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].val, void));
            }
            g_hob_hash_buckets[i] = ((HobHashNode *)F5_PTR_GET(g_hob_hash_nodes, void))[idx].next;
        }
    }
    tex_anim_reset();
}

void hob_node_tree_emit_meshes(HobEmitTreeNode *node, FilterEntry *filter) {

    while (node != NULL) {
        if (F5_PTR_LOAD(F5_PTR_GET(node->list, HobEmitRec *), HobEmitRec) != NULL) {
            HobEmitRec *rec = F5_PTR_LOAD(F5_PTR_GET(node->list, HobEmitRec *), HobEmitRec);
            do {
                s32 i = 0;
                while (F5_PTR_GET(filter[i].rec, HobEmitRec) != NULL && rec != F5_PTR_GET(filter[i].rec, HobEmitRec)) {
                    i++;
                }
                if (F5_PTR_GET(filter[i].rec, HobEmitRec) == NULL) {
                    tpool_io_lock();
                    record_emit_driver(rec);
                    tpool_io_unlock();
                }
                rec = F5_PTR_GET(rec->next, struct HobEmitRec);
            } while (rec != NULL);
        }
        if (F5_PTR_GET(node->child, struct HobEmitTreeNode) != NULL) {
            hob_node_tree_emit_meshes(F5_PTR_GET(node->child, struct HobEmitTreeNode), filter);
        }
        node = F5_PTR_GET(node->next, struct HobEmitTreeNode);
    }
}

HobSimpleInst *hob_inst_create_simple(HobSimpleModelDef *model_def, HobSimpleInst *model_instance) {

    HobSimpleSrcItem *item;

    if (model_instance == NULL) {
        model_instance = heap_alloc(0x98, 0);
    }
    model_def->ref_count++;
    model_instance->lod = 0;
    model_instance->slot_id = 0;
    model_instance->sub_state = 0;
    model_instance->alpha = 0;
    F5_PTR_SET(model_instance->dist_table, void, ((u8 *)k_hob_default_lod_dist_sq));
    F5_PTR_SET(model_instance->aux_data, HobSimpleSubNode, &model_instance->node);
    F5_PTR_SET(model_instance->subs_ptr_ref, HobSimpleSubNode *, &model_instance->aux_data);
    F5_PTR_SET(model_instance->def, HobSimpleModelDef, model_def);
    F5_PTR_SET(model_instance->root_next, void, NULL);
    F5_PTR_SET(model_instance->root_child, void, NULL);
    F5_PTR_SET(model_instance->root_parent, void, NULL);
    F5_PTR_SET(model_instance->node.next, void, NULL);
    F5_PTR_SET(model_instance->node.render_state, void, NULL);
    F5_PTR_SET(model_instance->node.aux_sub, struct HobSimpleSubNode, NULL);
    model_instance->flags = HOB_INST_FLAG_SIMPLE;
    item = F5_PTR_GET(F5_PTR_GET(model_def->lod0_list, HobSimpleSrcList)->first_item, HobSimpleSrcItem);
    model_instance->node.flags = item->flags | (HOB_MESH_FLAG_EMISSIVE | HOB_MESH_FLAG_ACTIVE);
    model_instance->node.render_flags = item->render_flags;
    model_instance->anim_id = 0xFFFF;
    F5_PTR_SET(model_instance->node.src, void, item);
    model_instance->node.alpha_val = 0xFF;
    model_instance->node.color_b = 0xFF;
    model_instance->node.color_g = 0xFF;
    model_instance->node.color_r = 0xFF;
    node_pending_pair_clear(&model_instance->node);
    if (F5_PTR_GET(model_instance->def, HobSimpleModelDef)->fx_type != 0) {
        tex_anim_attach_model(F5_PTR_GET(model_instance->def, HobSimpleModelDef), model_instance, F5_PTR_GET(model_instance->def, HobSimpleModelDef)->fx_type);
    }
    return model_instance;
}

void hob_inst_set_lod(HobLodInst *model_instance, s32 lod) {
    HobLodModelDef *sub = F5_PTR_GET(model_instance->def, HobLodModelDef);
    s32 *p = F5_PTR_GET(sub->lods[lod], s32);
    HobLodGeomInfo *info;
    HobLodBoneNode *node;
    HobLodBoneNode *extra;
    u16 count;
    s32 i;

    if (p == NULL) {
        return;
    }
    info = F5_PTR_GET(sub->geom, HobLodGeomInfo);
    if (info->sub_count < ((u16 *)p)[1]) {
        return;
    }
    node = model_instance->nodes;
    if (model_instance->flags & HOB_INST_FLAG_WRECK_LOD) {
        return;
    }
    p++;
    count = info->node_count;
    extra = &model_instance->nodes[count];
    for (i = 0; i < count; i++, node++, p++) {
        if (*p != 0) {
            F5_PTR_SET(node->subs, struct HobLodBoneNode, extra);
            do {
                HobLodBoneNode *next = NULL;
                if (p[1] != 0) {
                    next = extra + 1;
                }
                F5_PTR_SET(extra->next, struct HobLodBoneNode, next);
                F5_PTR_SET(extra->src, void, (void *)*p++);
                extra++;
            } while (*p != 0);
        } else {
            F5_PTR_SET(node->subs, struct HobLodBoneNode, NULL);
        }
    }
    model_instance->lod = lod;
}

s32 hob_inst_set_destroyed_lod(HobWreckInst *model_instance) {
    HobWreckModelDef *sub = F5_PTR_GET(model_instance->def, HobWreckModelDef);
    s32 *aux_ptr = F5_PTR_GET(sub->aux_ptr, s32);
    HobWreckBoneNode *node;
    if (aux_ptr == NULL) {
        return 0;
    }
    node = &model_instance->nodes[F5_PTR_GET(sub->geom, HobWreckGeomInfo)->node_count];
    F5_PTR_SET(model_instance->nodes[0].next_sibling, void, NULL);
    model_instance->flags |= HOB_INST_FLAG_WRECK_LOD;
    F5_PTR_SET(node->next, struct HobWreckBoneNode, NULL);
    F5_PTR_SET(node->src, void, (void *)aux_ptr[1]);
    F5_PTR_SET(model_instance->nodes[0].subs, struct HobWreckBoneNode, node);
    return 1;
}

void hob_inst_enqueue_draw(HobDrawViewportList *viewport, HobDrawInst *model_instance, s32 visibility_mask, s32 draw_layer) {
    HobDrawModelDef *sub = F5_PTR_GET(model_instance->def, HobDrawModelDef);

    if (sub->model_flags & HOB_MODEL_FLAG_STREAMED) {
        sub->use_count++;
        if (!(sub->model_flags & HOB_MODEL_FLAG_LOADED)) {
            model_instance->alpha = 0;
            model_instance->flags &= ~HOB_INST_FLAG_STREAM_READY;
            return;
        }
        if (!(model_instance->flags & HOB_INST_FLAG_STREAM_READY)) {
            model_instance->flags |= HOB_INST_FLAG_STREAM_READY;
            model_instance->alpha = 10;
            hob_inst_set_alpha_clamped(model_instance, 0);
        }
        if (!(model_instance->flags & HOB_INST_FLAG_DIST_FADE)) {
            if (model_instance->alpha < 0xFF) {
                hob_inst_set_alpha_clamped(model_instance, 0xFF);
            }
        }
    }
    if (visibility_mask != 0) {
        s32 byte_off = draw_layer * (s32)sizeof(F5_PTR_CELL(void));
        F5_PTR_CELL(void) *base = viewport->draw_lists;
        void *prev;
        while (visibility_mask != 0) {
            F5_PTR_CELL(void) *cell = (F5_PTR_CELL(void) *)((u8 *)base + byte_off);
            prev = F5_PTR_GET(*cell, void);
            F5_PTR_SET(*cell, void, &model_instance->draw_next);
            byte_off += (s32)sizeof(HobDrawViewportList);
            visibility_mask >>= 1;
        }
        F5_PTR_SET(model_instance->draw_next, void, prev);
    }
}

void hob_inst_release_slot(HobInst *model_instance) {
    u8 slot_id;
    slot_id = model_instance->slot_id;
    if (slot_id != 0 && !(model_instance->flags & HOB_INST_FLAG_KEEP_SLOT)) {
        g_hob_slot_free_stack[++g_hob_slot_free_top] = model_instance->slot_id;
        model_instance->slot_id = 0;
    }
}

HobNamedBoneNode *hob_inst_find_node_by_name(HobNamedInst *model_instance, u8 *node_name, s32 *out_index) {
    HobBoneNameTag *tag = F5_PTR_GET(F5_PTR_GET(model_instance->def, HobNamedModelDef)->bone_names, HobBoneNameTag);

    if (tag == NULL) {
        return NULL;
    }
    while (tag->name[0] != 0) {
        s32 i;
        for (i = 0; i < 9 && tag->name[i] == node_name[i]; i++) {
            if (node_name[i] == 0) {
                if (out_index != NULL) {
                    *out_index = F5_PTR_GET(F5_PTR_GET(model_instance->def, HobNamedModelDef)->geom, HobNamedGeomInfo)->entries[tag->idx].node_id;
                }
                return &model_instance->nodes[tag->idx];
            }
        }
        tag++;
    }
    return NULL;
}

static __inline__ HobTagMeshItem *find_item(HobTagTreeNode *node, s32 target) {
    HobTagMeshItem *item;

    while (node != NULL) {
        item = F5_PTR_LOAD(F5_PTR_GET(node->items, HobTagMeshItem *), HobTagMeshItem);
        while (item != NULL) {
            if (item->src_mesh == target) {
                return item;
            }
            item = F5_PTR_GET(item->next, struct HobTagMeshItem);
        }
        if (F5_PTR_GET(node->child, struct HobTagTreeNode) != NULL) {
            item = hob_node_tree_find_mesh(F5_PTR_GET(node->child, struct HobTagTreeNode), target);
            if (item != NULL) {
                return item;
            }
        }
        node = F5_PTR_GET(node->next, struct HobTagTreeNode);
    }
    return NULL;
}

HobTagNameEntry *hob_inst_find_tag_by_name(HobTagInst *model_instance, u8 *tag_name, HobTagMeshItem **out_item) {
    HobTagNameEntry *entry = F5_PTR_GET(F5_PTR_GET(model_instance->def, HobTagModelDef)->tag_entries, HobTagNameEntry);

    if (entry == NULL) {
        return NULL;
    }
    while (entry->mesh_ptr != 0) {
        u32 i;
        for (i = 0; i < 7 && entry->name[i] == tag_name[i]; i++) {
            if (tag_name[i] == 0) {
                if (out_item != NULL) {
                    *out_item = find_item(&model_instance->root, entry->mesh_ptr);
                }
                return entry;
            }
        }
        entry++;
    }
    return NULL;
}

static __inline__ void build_mtx(Mtx4x3 *out, HobWorldBoneNode *node) {

    Mtx4x3 chain_mtx[2];
    s32 toggle = 0;
    Mtx4x3 *cur;
    Mtx4x3 *dst;

    if (F5_PTR_GET(node->parent, struct HobWorldBoneNode) == NULL) {
        c_memcpy(out, &node->mtx, sizeof(Mtx4x3));
        return;
    }
    cur = &node->mtx;
    node = F5_PTR_GET(node->parent, struct HobWorldBoneNode);
    while (node != NULL) {
        dst = out;
        if (F5_PTR_GET(node->parent, struct HobWorldBoneNode) != NULL) {
            toggle++;
            dst = &chain_mtx[toggle & 1];
        }
        mtx34_mul(&node->mtx, cur, dst);
        cur = dst;
        node = F5_PTR_GET(node->parent, struct HobWorldBoneNode);
    }
}

void hob_node_compute_world_mtx(Mtx4x3 *out, HobWorldBoneNode *node) {
    build_mtx(out, node);
}

void hob_node_compute_world_pos(Vec3f *out, HobWorldBoneNode *node, HobPivotSpec *pivot) {

    Mtx4x3 mat;

    build_mtx(&mat, node);
    if (pivot->model_flags & 1) {
        mtx34_transform_point(&mat, &pivot->pivot_pos, out);
    } else {
        out->x = mat.pos.x;
        out->y = mat.pos.y;
        out->z = mat.pos.z;
    }
}

f32 hob_inst_get_bounding_radius(HobRadiusInst *model_instance) {
    return F5_PTR_GET(model_instance->def, HobRadiusModelDef)->bounding_radius;
}

void hob_inst_update_mesh_flags(u32 **node_ptr, u32 mesh, s32 set_flags, s32 clear_flags, s32 set_flags_high, s32 clear_flags_high) {
    if (node_ptr != NULL) {
        hob_node_tree_set_flags(F5_PTR_LOAD(node_ptr, u32)[4], set_flags, clear_flags, set_flags_high, clear_flags_high);
        return;
    }
    hob_mesh_list_set_flags(mesh, set_flags, clear_flags, set_flags_high, clear_flags_high);
}

void hob_mesh_replace_material(HobColorObj *mesh_obj, u16 material_id, u16 new_material_id) {
    HobFaceListNode *mesh = (HobFaceListNode *)F5_PTR_GET(mesh_obj->meshes, HobColorMesh);
    while (mesh != NULL) {
        s32 cnt = mesh->cnt;
        SubPoly *poly = (SubPoly *)F5_PTR_GET(mesh->ptr, u8);
        while (cnt > 0) {
            u32 w = poly->mat_word;
#ifdef PC_PORT
            /* PC_PORT: runtime SubPoly.mat_word packs u16 mat_idx at byte +0x08 (low 16 bits on little-endian x86-64 via F5_PACK_MAT_ONLY), whereas N64 big-endian packs it in the high 16 bits (w >> 16). */
            if (material_id == INVALID_IDX_U16 || (w & HOB_MAT_FLAGS_MASK) == material_id) {
                poly->mat_word = (w & ~HOB_MAT_FLAGS_MASK) | (u32)new_material_id;
            }
#else
            if (material_id == INVALID_IDX_U16 || (w >> 16) == material_id) {
                poly->mat_word = (w & HOB_MAT_FLAGS_MASK) | ((u32)new_material_id << 16);
            }
#endif
            cnt--;
            poly = (SubPoly *)((u8 *)poly + ((poly->poly_hdr & HOB_FACE_HDR_STRIDE_MASK) >> 22));
        }
        mesh = F5_PTR_GET(mesh->next, struct HobFaceListNode);
    }
}

s32 hob_inst_get_hardpoint_count(HobHpInst *model_instance, u8 *hardpoint_name, s32 *out_index) {
    HardpointEntry *p = (HardpointEntry *)F5_PTR_GET(F5_PTR_GET(model_instance->model, HobHpModelDef)->hardpoints, u8);
    s32 idx = 0;

    while (p->name[0] != 0) {
        s32 i;
        for (i = 0; i < 6 && p->name[i] == hardpoint_name[i] && p->name[i] != 0; i++) {
        }
        if (p->name[i] == hardpoint_name[i] && p->name[i] == 0) {
            if (out_index != NULL) {
                *out_index = idx;
            }
            return p->count;
        }
        idx++;
        p = (HardpointEntry *)((EntryHdr *)((HardpointData *)p + p->count) + 1);
    }
    if (out_index != NULL) {
        *out_index = -1;
    }
    return 0;
}

void *hob_inst_get_hardpoint_local(HobHpInst *model_instance, u8 *hardpoint_name, s32 hardpoint_index) {
    HardpointEntry *p = (HardpointEntry *)F5_PTR_GET(F5_PTR_GET(model_instance->model, HobHpModelDef)->hardpoints, u8);

    while (p->name[0] != 0) {
        s32 i;
        for (i = 0; i < 6 && p->name[i] == hardpoint_name[i] && p->name[i] != 0; i++) {
        }
        if (p->name[i] == hardpoint_name[i] && p->name[i] == 0) {
            return (EntryHdr *)((HardpointData *)p + hardpoint_index) + 1;
        }
        p = (HardpointEntry *)((EntryHdr *)((HardpointData *)p + p->count) + 1);
    }
    return NULL;
}

s32 hob_hardpoint_iter_begin(HobHpInst *model_instance, HobHardpointIter *iterator) {
    extern s32 name_table_entry_walk();

    HardpointEntry *entry;

    iterator->name_first = 0;
    entry = (HardpointEntry *)F5_PTR_GET(F5_PTR_GET(model_instance->model, HobHpModelDef)->hardpoints, u8);
    F5_PTR_SET(iterator->next_entry, void, NULL);
    iterator->count = 0;
    if ((entry != NULL) && (entry->name[0] != 0)) {
        name_table_entry_walk(iterator, entry);
        iterator->count = (s16)entry->count;
        F5_PTR_SET(iterator->next_entry, void, (EntryHdr *)((HardpointData *)entry + entry->count) + 1);
        return 1;
    }
    return 0;
}

s32 hob_hardpoint_iter_next(HobHardpointIter *iterator) {
    extern s32 name_table_entry_walk(void *, void *);

    HardpointEntry *entry;

    entry = F5_PTR_GET(iterator->next_entry, HardpointEntry);
    if ((entry != NULL) && (entry->name[0] != 0)) {
        name_table_entry_walk(iterator, entry);
        iterator->count = (s16)entry->count;
        F5_PTR_SET(iterator->next_entry, void, (EntryHdr *)((HardpointData *)entry + entry->count) + 1);
        return 1;
    }
    F5_PTR_SET(iterator->next_entry, void, NULL);
    iterator->name_first = 0;
    iterator->count = 0;
    return 0;
}

void hob_mesh_list_set_flags(HobRelocMeshObj *mesh, s32 set_flags, s32 clear_flags, s32 set_flags_high, s32 clear_flags_high) {
    HobRelocMeshObj *cur;

    cur = mesh;
    if (cur != NULL) {
        do {
            cur->flags8 = (cur->flags8 & ~clear_flags) | set_flags;
            cur->flagsC = (cur->flagsC & ~clear_flags_high) | set_flags_high;
            cur = F5_PTR_GET(cur->next, struct HobRelocMeshObj);
        } while (cur != NULL);
    }
}

void hob_node_tree_set_flags(HobFlagTreeNode *node, s32 set_flags, s32 clear_flags, s32 set_flags_high, s32 clear_flags_high) {
    HobRelocMeshObj *mesh_head;
    HobRelocMeshObj *mesh_cur;
    HobFlagTreeNode *cur_node;

    cur_node = node;
    if (cur_node != NULL) {
        do {
            mesh_head = F5_PTR_GET(*F5_PTR_GET(cur_node->mesh_list_ptr, F5_PTR_CELL(HobRelocMeshObj)), HobRelocMeshObj);
            if (mesh_head != NULL) {
                mesh_cur = mesh_head;
                do {
                    mesh_cur->flags8 = (mesh_cur->flags8 & ~clear_flags) | set_flags;
                    mesh_cur->flagsC = (mesh_cur->flagsC & ~clear_flags_high) | set_flags_high;
                    mesh_cur = F5_PTR_GET(mesh_cur->next, struct HobRelocMeshObj);
                } while (mesh_cur != NULL);
            }
            if (F5_PTR_GET(cur_node->child, struct HobFlagTreeNode) != NULL) {
                hob_node_tree_set_flags(F5_PTR_GET(cur_node->child, struct HobFlagTreeNode), set_flags, clear_flags, set_flags_high, clear_flags_high);
            }
            cur_node = F5_PTR_GET(cur_node->next, struct HobFlagTreeNode);
        } while (cur_node != NULL);
    }
}

void hob_node_tree_scale_colors(HobFlagTreeNode *node, HobColorScale *color_scale) {
    HobColorObj *color_obj;
    HobFlagTreeNode *child;
    HobFlagTreeNode *cur_node;

    cur_node = node;
    if (cur_node != NULL) {
        do {
            color_obj = F5_PTR_GET(*F5_PTR_GET(cur_node->mesh_list_ptr, F5_PTR_CELL(HobColorObj)), HobColorObj);
            if (color_obj != NULL) {
                hob_mesh_scale_vertex_colors(color_obj, color_scale);
            }
            child = F5_PTR_GET(cur_node->child, struct HobFlagTreeNode);
            if (child != NULL) {
                hob_node_tree_scale_colors(child, color_scale);
            }
            cur_node = F5_PTR_GET(cur_node->next, struct HobFlagTreeNode);
        } while (cur_node != NULL);
    }
}

HobSearchMeshItem *hob_node_tree_find_mesh(HobSearchTreeNode *node, s32 target) {
    HobSearchMeshItem *item;

    while (node != NULL) {
        item = F5_PTR_LOAD(F5_PTR_GET(node->items, HobSearchMeshItem *), HobSearchMeshItem);
        while (item != NULL) {
            if (item->src_mesh == target) {
                return item;
            }
            item = F5_PTR_GET(item->next, struct HobSearchMeshItem);
        }
        if (F5_PTR_GET(node->child, struct HobSearchTreeNode) != NULL) {
            item = hob_node_tree_find_mesh(F5_PTR_GET(node->child, struct HobSearchTreeNode), target);
            if (item != NULL) {
                return item;
            }
        }
        node = F5_PTR_GET(node->next, struct HobSearchTreeNode);
    }
    return NULL;
}
