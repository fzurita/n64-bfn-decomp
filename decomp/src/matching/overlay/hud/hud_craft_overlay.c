/* Merged Pure-C TU: overlay/hud/hud_craft_overlay (27 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "script_vm_ops.h"
#include "bfn_vec3f.h"

typedef union HudCraftRadarRuleFlagsUnion {
    s16 signed_flags[1];
    u16 unsigned_flags[1];
} HudCraftRadarRuleFlagsUnion;
extern HudCraftRadarRuleFlagsUnion g_hud_craft_radar_rule_flags;

#define HUD_SPRITE_FLAG_NORMAL       0x02400003
#define HUD_SPRITE_FLAG_MIRROR_X     0x02402003

#define HUD_ALPHA_TIMER_MAX_ACTIVE   0xFFFEU
#define HUD_ALPHA_FADE_IN_START      0x100U
#define HUD_ALPHA_FADE_IN_END        0x180U
#define HUD_ALPHA_HOLD_END           0x680U
#define HUD_ALPHA_FADE_OUT_END       0x780U

typedef enum PauseMenuItemFlags {
    PMENU_FLAG_SELECTABLE        = 0x0001,
    PMENU_FLAG_TOGGLE_MISSION    = 0x0002,
    PMENU_FLAG_TOGGLE_OPT        = 0x0004,
    PMENU_FLAG_TOGGLE_ANY        = 0x0006,
    PMENU_FLAG_OBJECTIVE         = 0x0010,
    PMENU_FLAG_SUBMENU           = 0x0020,
    PMENU_FLAG_RESUME            = 0x0040,
    PMENU_FLAG_EXIT_LEVEL        = 0x0080,
    PMENU_FLAG_INVERT_OPT        = 0x0100,
    PMENU_FLAG_VOLUME_SLIDER     = 0x0200,
    PMENU_FLAG_SLIDER_LABEL      = 0x0400,
    PMENU_FLAG_SLIDER_BAR        = 0x0800,
    PMENU_FLAG_SPACER            = 0x1000,
    PMENU_FLAG_DISABLE_SEL_MASK  = 0x1FFE,
    PMENU_FLAG_KEEP_STYLE_MASK   = 0x1FFF,
    PMENU_FLAG_DIMMED            = 0x4000,
    PMENU_FLAG_HEADER_WHITE      = 0x8000
} PauseMenuItemFlags;

enum {
    PMENU_ID_SIDE_LEFT           = 0x49,
    PMENU_ID_SIDE_RIGHT          = 0x4A,
    GAME_SAVE_OPT_HUD_ENABLE     = 0x20,
    BITSET_WORD_MASK             = 0x1F
};

#define RADAR_TEX_SIZE               0x800
#define RADAR_TEX_ADDR_MASK          0x7FF
#define RADAR_ROW_MASK               0x3F
#define RADAR_COL_BYTE_MASK          0x1F
#define RADAR_ROW_STRIDE             0x20
#define RADAR_HALF_SPAN              32
#define RADAR_MAX_WAYPOINTS          32
#define RADAR_NIBBLE_LO_MASK         0x0F
#define RADAR_NIBBLE_HI_MASK         0xF0
#define RADAR_WALL_PX_HI             0xB0
#define RADAR_WALL_PX_LO             0x0B
#define RADAR_BLIP_COL_SINGLE        0x0E
#define RADAR_BLIP_COL_SINGLE_HI     0xE0
#define RADAR_BLIP_COL_BLINK         0x0F
#define RADAR_BIT_MSB                0x80
#define RADAR_HMAP_BIAS              0x80
#define RADAR_PACKED_HI_MASK         0xFF00
#define RADAR_PACKED_LO_MASK         0xFF
#define RADAR_ENT_FLAG_BLINK         0x100

#define SCRIPT_REF_ID_MASK           0x7F
#define SCRIPT_REF_LOW16_MASK        0xFFFF
#define SCRIPT_FLAG_MAX_COUNT        0x7FU
#define SCRIPT_FLAG_WORD_MASK        0x1F

typedef enum HudCraftSpriteSlot {
    HUD_SPRITE_FADE_WIPE     = 0,
    HUD_SPRITE_AMMO          = 1,
    HUD_SPRITE_CRAFT_L       = 2,
    HUD_SPRITE_WPN_ALT       = 3,
    HUD_SPRITE_WPN_ICON_L    = 4,
    HUD_SPRITE_RADAR_HALO    = 5,
    HUD_SPRITE_RADAR_L       = 6,
    HUD_SPRITE_PLAYER_ID     = 7,
    HUD_SPRITE_CRAFT_R       = 8,
    HUD_SPRITE_WPN_PRI       = 9,
    HUD_SPRITE_RADAR_R       = 10,
    HUD_SPRITE_PANEL_FRAME_1 = 11,
    HUD_SPRITE_PANEL_FRAME_2 = 12,
    HUD_SPRITE_PANEL_FRAME_3 = 13
} HudCraftSpriteSlot;

typedef enum HudMenuInputDir {
    HUD_MENU_DIR_UP    = 0,
    HUD_MENU_DIR_DOWN  = 1,
    HUD_MENU_DIR_LEFT  = 2,
    HUD_MENU_DIR_RIGHT = 3,
    HUD_MENU_BTN_B     = 4,
    HUD_MENU_BTN_START = 5,
    HUD_MENU_BTN_A     = 6
} HudMenuInputDir;

typedef struct {
    u8 r, g, b, a;
} CraftColorRGBA;
typedef struct {
    u8 r, g, b, a;
    u8 pad[4];
} CraftColorEntry;
typedef struct {
    u8 pad_00[0x3AC];
    CraftColorRGBA col; /* 0x3AC */
    u8 pad_3B0[0x14];
    CraftColorRGBA col2; /* 0x3C4 */
    u8 pad_3C8[0x24];
    s32 value;
    f32 scale_x;
    f32 scale_y;
    f32 offset;
} CraftHudGauge;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} CraftColor4;
typedef struct {
    u8 pad0[0x3B4];
    CraftColor4 color_a;
    u8 pad3B8[0x10];
    CraftColor4 color_b;
} CraftChargeScale;
typedef struct {
    u8 pad0[0x110];
    s32 secondary_weapon;
    u8 pad114[4];
    s32 craft_type;
} CraftSlotWeaponInfo;
typedef struct {
    u8 pad0[0x144];
    u16 flags;
    u8 pad146[0x6A];
    F5_PTR_CELL(CraftSlotWeaponInfo) ship;
} CraftPlayerMgrSlot;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Rgba;
typedef struct {
    s8 x;
    s8 y;
} PairS8;
typedef struct {
    u16 w;
    u16 h;
} ScreenDim;
typedef struct {
    u8 pad0[0x148];
    s32 ammo;
} CraftAmmoState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(CraftAmmoState) sub;
    u8 pad70[0x118 - 0x70];
    s32 craftIdx;
} CraftPlayerCraft;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(CraftPlayerCraft) slots[4];
} CraftPlayerCraftMgr;
typedef struct {
    F5_PTR_CELL(void) next;     /* 0x00 */
    u16 w;          /* 0x04 */
    u16 h;          /* 0x06 */
    F5_PTR_CELL(void) tex;      /* 0x08 */
    F5_PTR_CELL(void) texture;     /* 0x0C */
    u32 flags;      /* 0x10 */
    f32 x;          /* 0x14 */
    f32 y;          /* 0x18 */
    f32 z;          /* 0x1C */
    f32 sx;         /* 0x20 */
    f32 sy;         /* 0x24 */
    Rgba color;     /* 0x28 */
    u8 pad2C[0x10]; /* 0x2C */
} CraftHudSprite;
typedef struct {
    u16 tex_radar[2];   /* 0x000 */
    u16 tex_player_id;  /* 0x004 */
    u16 tex_radarhalo;  /* 0x006 */
    u8 pad8[4];         /* 0x008 */
    u16 tex_craft;      /* 0x00C */
    u16 tex_weapon;     /* 0x00E */
    u16 flags;          /* 0x010 */
    u16 tex_ammo_tens;  /* 0x012 */
    u16 tex_ammo_ones;  /* 0x014 */
    u16 tex_slots[3];   /* 0x016 */
    u8 pad1C[4];        /* 0x01C */
    F5_PTR_CELL(void) texture;        /* 0x020 */
    u16 secfont[10];    /* 0x024 */
    u16 tex_wb;         /* 0x038 */
    u16 tex_wp;         /* 0x03A */
    u16 tex_ih1;        /* 0x03C */
    u16 tex_ih2;        /* 0x03E */
    u16 tex_ih3;        /* 0x040 */
    u16 pad42;          /* 0x042 */
    CraftHudSprite sprites[14]; /* 0x044 .. 0x38C */
    s16 x;         /* 0x38C */
    s16 y;         /* 0x38E */
    s16 scale_x;         /* 0x390 */
    s16 scale_y;         /* 0x392 */
    u8 pad394[0x10];    /* 0x394 */
    Rgba colors[14];    /* 0x3A4 .. 0x3DC */
    u16 alpha;         /* 0x3DC */
    u16 pad3DE;         /* 0x3DE */
    F5_PTR_CELL(void) color;       /* 0x3E0 */
    F5_PTR_CELL(void) flags2;       /* 0x3E4 */
    s32 craftIdx;       /* 0x3E8 */
    u32 playerSlot;     /* 0x3EC */
    u32 render_state;         /* 0x3F0 */
    u32 render_state2;         /* 0x3F4 */
    u32 render_state3;         /* 0x3F8 */
    f32 scale;         /* 0x3FC */
    f32 fadeSpeed;      /* 0x400 */
    f32 fadeVal;        /* 0x404 */
    F5_PTR_CELL(void) model_a;       /* 0x408 */
    F5_PTR_CELL(void) model_b;       /* 0x40C */
    s32 model_count;         /* 0x410 */
    s32 state;         /* 0x414 */
    u8 active;          /* 0x418 */
    u8 pad419[0x808 - 0x419];
    s32 emitter;         /* 0x808 */
    f32 haloAlpha;      /* 0x80C */
    u8 weaponIcon;      /* 0x810 */
    u8 weaponColor;     /* 0x811 */
    s8 emitter_active;          /* 0x812 */
    u8 pad813;          /* 0x813 */
} CraftHudState;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(CraftHudState) hud;
} CraftHudOwner;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) listHead;     /* 0x08 */
    u8 padC[4];
    s16 w;              /* 0x10 */
    s16 h;              /* 0x12 */
} RenderView;
typedef struct CraftRadarDrawNode {
    F5_PTR_CELL(struct CraftRadarDrawNode) next;
} CraftRadarDrawNode;
typedef struct {
    F5_PTR_CELL(RenderView) view;   /* 0x00 */
    u8 pad4[0x18];
    F5_PTR_CELL(CraftRadarDrawNode) radar_list_head; /* 0x1C */
} CraftDrawCtx;
typedef struct {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 err;
    u8 pad_05;
} CraftPadState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    u8 r, g, b, a;
    s32 flags;
    s16 w;
    s16 h;
    u8 flags_r, flags_g, flags_b, flags_a;
    u8 alpha, flags2;
    s16 index;
} CraftMenuSlot;
typedef struct {
    u16 flags;
    s16 id;
    s16 item_val;
} MenuItem;
typedef struct {
    u8 pad00[0x3EC];
    s32 ctrl;
    u8 pad3F0[0x18];
    F5_PTR_CELL(void) model_a;
    F5_PTR_CELL(void) model_b;
    F5_PTR_CELL(void) model_count;
    F5_PTR_CELL(void) state2;
    u8 state;
    u8 pad419[0x03];
    f32 fade;
    f32 anim_phase;
    u8 pad424[0x3C0];
    u16 saved_ab60[2];
    u8 pad7E8[0x04];
    s8 page2;
    u8 pad7ED;
    s16 sel_idx;
    u8 page;
    u8 btn_held;
    u8 save_delay;
    u8 pad7F3;
    f32 pulse_t;
    f32 anim_t;
    f32 repeat_timer;
    f32 light_ang;
    f32 scale;
    F5_PTR_CELL(CraftMenuSlot) slots;
} CraftPauseMenu;
typedef struct {
    u32 save_flags;
    u32 flags[2];
    u8 vol[3];
} CraftSaveData;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} VecPad40;
typedef struct {
    ColorRGBA c;
    u8 pad[0x3C];
} ColorPad40;
typedef struct {
    Vec3f pos;
    Vec3f axis;
    u8 pad[0x28];
} MatPair40;
typedef struct {
    f32 q[4];
    u8 pad[0x30];
} QuatPad40;
typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 flags2;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 scale_x;
    /* 0x10 */ f32 scale_y;
    /* 0x14 */ ColorRGBA color;
    /* 0x18 */ s32 color2;
    /* 0x1C */ s16 char_w;
    /* 0x1E */ s16 char_h;
    /* 0x20 */ u8 r;
    /* 0x21 */ u8 g;
    /* 0x22 */ u8 b;
    /* 0x23 */ u8 a;
    /* 0x24 */ u8 alpha;
    /* 0x25 */ s8 flags3;
    /* 0x26 */ s16 index;
} CraftTextStyle;
typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} GlyphPos;
typedef struct CraftTextLayer {
               F5_PTR_CELL(struct CraftTextLayer) next;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 pad06;
               F5_PTR_CELL(u16) chars;
               F5_PTR_CELL(GlyphPos) pos;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ s32 text;
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ ColorRGBA color;
} CraftTextLayer;
typedef struct DrawNode {
    F5_PTR_CELL(struct DrawNode) next;
} DrawNode;
typedef struct {
    /* 0x00 */ u8 pad00[0x08];
               F5_PTR_CELL(DrawNode) list;
    /* 0x0C */ u8 pad0C[0x06];
    /* 0x12 */ s16 screen_h;
} ScreenInfo;
typedef struct {
                F5_PTR_CELL(ScreenInfo) screen;
    /* 0x004 */ u8 pad004[0x25C];
    /* 0x260 */ f32 dt;
} CraftRenderCtx;
typedef struct CraftMeshNode {
               F5_PTR_CELL(struct CraftMeshNode) next;
    /* 0x04 */ u8 pad04[0x08];
    /* 0x0C */ s32 flags;
               F5_PTR_CELL(void) model;
} CraftMeshNode;
typedef struct {
    F5_PTR_CELL(CraftMeshNode) node;
} CraftMeshNodeRef;
typedef struct {
    /* 0x00 */ u8 pad00[0x14];
               F5_PTR_CELL(u16) part_count;
    /* 0x18 */ u8 pad18[0x24];
    /* 0x3C */ f32 scale;
} ModelDef;
typedef struct {
    /* 0x00 */ u8 pad00[0x10];
               F5_PTR_CELL(CraftMeshNode) head;
    /* 0x14 */ u8 pad14[0x30];
} CraftModelPart;
typedef struct {
               F5_PTR_CELL(ModelDef) def;
    /* 0x04 */ u8 pad04[0x0C];
    /* 0x10 */ union {
        struct {
            u8 pad00[0x14];
            f32 mat[16];
        } m;
        CraftModelPart parts[1];
    } u;
} CraftModelInst;
typedef struct {
    /* 0x000 */ u8 pad000[0x38];
    /* 0x038 */ u16 flags;
    /* 0x03A */ u8 pad03A[0x3CE];
                F5_PTR_CELL(CraftModelInst) model0;
                F5_PTR_CELL(CraftModelInst) model1;
    /* 0x410 */ F5_PTR_CELL(CraftMeshNodeRef) model2;
    /* 0x414 */ u8 pad414[0x04];
    /* 0x418 */ u8 state;
    /* 0x419 */ u8 pad419[0x03];
    /* 0x41C */ f32 anim_t;
    /* 0x420 */ f32 light_ang;
    /* 0x424 */ u8 pad424[0x54];
    /* 0x478 */ f32 scale;
    /* 0x47C */ u8 pad47C[0x372];
    /* 0x7EE */ s16 sel_idx;
    /* 0x7F0 */ u8 page;
    /* 0x7F1 */ u8 pad7F1[0x03];
    /* 0x7F4 */ f32 pulse_t;
    /* 0x7F8 */ u8 pad7F8[0x10];
                F5_PTR_CELL(CraftTextStyle) styles;
} CraftPauseMenuAlt;
typedef struct {
    /* 0x00 */ u8 pad00[0x0C];
    /* 0x0C */ u8 vol0;
    /* 0x0D */ u8 vol1;
    /* 0x0E */ u8 vol2;
} SaveVols;
typedef struct {
    /* 0x00 */ u8 pad00[0x09];
    /* 0x09 */ u8 obj_done_mask;
    /* 0x0A */ u8 obj_hide_mask;
} MissionObjState;
typedef struct {
    /* 0x00 */ u8 pad00[0x64];
    /* 0x64 */ Vec3f dir;
} LightStruct;
typedef struct {
    u8 pad_00[0x34];
    f32 scale;
} CraftSub;
typedef struct {
    u8 pad_00[0x6C];
    F5_PTR_CELL(CraftSub) sub;
    u8 pad_70[0x7C];
    f32 scale;
} CraftObj;
typedef struct {
    u8 pad_00[0x144];
    u16 flags;
    u8 pad_146[0x6A];
    F5_PTR_CELL(CraftObj) objs[2];
} CraftGlobalPlayer;
typedef struct BfLayerRec {
               F5_PTR_CELL(struct BfLayerRec) next;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
               F5_PTR_CELL(void) tile_table;
    /* 0x0C */ u8 pad_0c[0x4];
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0x4];
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x10];
} BfLayerRec;
typedef struct {
    u8 pad_00[0xB];
    u8 flags;
} CraftStruct;
typedef struct {
    /* 0x000 */ u8 map[64][32];
    /* 0x800 */ u8 pad_800[0x5AC];
    /* 0xDAC */ f32 scale_x;
    /* 0xDB0 */ f32 scale_y;
    /* 0xDB4 */ f32 off_x;
    /* 0xDB8 */ f32 off_y;
    /* 0xDBC */ u8 pad_DBC[0x04];
    /* 0xDC0 */ s32 center_y;
} CraftMinimap;
typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
               F5_PTR_CELL(u8) heightmap;
} CraftTerrain;
typedef struct {
    /* 0x000 */ u8 map[64][32];
    /* 0x800 */ u8 pad_800[0x5AC];
    /* 0xDAC */ f32 scale_x;
    /* 0xDB0 */ f32 scale_y;
    /* 0xDB4 */ f32 off_x;
    /* 0xDB8 */ f32 off_y;
    /* 0xDBC */ u8 pad_DBC[0x04];
    /* 0xDC0 */ s32 center_y;
    /* 0xDC4 */ u8 pad_DC4[0x04];
                F5_PTR_CELL(u8) bits;
    /* 0xDCC */ u16 w;
    /* 0xDCE */ u16 h;
} CraftMinimapAlt;
typedef struct {
    u8 tex[0xDAC];
    f32 scale_x;  /* 0xDAC */
    f32 scale_y;  /* 0xDB0 */
    f32 off_x;    /* 0xDB4 */
    f32 off_y;    /* 0xDB8 */
    s32 center_x; /* 0xDBC */
} CraftRadar;
typedef struct {
    u8 pad_00[0x50];
    F5_PTR_CELL(u8) hmap;
} CraftLevel;
typedef struct {
    u8 tex[0xDAC];
    f32 scale_x;  /* 0xDAC */
    f32 scale_y;  /* 0xDB0 */
    f32 off_x;    /* 0xDB4 */
    f32 off_y;    /* 0xDB8 */
    s32 center_x; /* 0xDBC */
    u8 pad_DC0[8];
    F5_PTR_CELL(u8) bitmap;   /* 0xDC8 */
    u16 width;    /* 0xDCC */
    u16 height;   /* 0xDCE */
} CraftRadarAlt;
typedef struct {
    u16 w;
    u16 h;
    u8 pad04[0x0C];
    f32 scale_x;
    u8 pad14[4];
    f32 scale_y;
    f32 off_x;
    u8 pad20[4];
    f32 off_y;
} CraftMapInfo;
typedef struct {
    u8 pad00[0x34];
    f32 scale_x;
    f32 scale_y;
} CraftWorldOrigin;
typedef struct {
    F5_PTR_CELL(CraftWorldOrigin) origin;
} CraftWorldSector;
typedef struct {
    s32 flags;
    s32 flags2;
    s32 tex_addr;
    s16 vtx0;
    s16 vtx1;
    s16 vtx2;
    s16 vtx3;
    s16 uv_u0;
    s16 uv_v0;
    s16 uv_u1;
    s16 uv_v1;
    s16 uv_u2;
    s16 uv_v2;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} CraftRadarTri;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} RadarVtx;
typedef struct {
    u32 flags;
    u32 render_state;
    F5_PTR_CELL(void) pixels;
    u8 pad0C[0x1C];
} CraftInstRec;
typedef struct {
    u16 id;
    u16 slot;
} CraftTexMat;
typedef struct {
    u8 tex[0x800];
    F5_PTR_CELL(void) tex_ptr;
    s16 header_flags;
    s16 pad806;
    char name[0x10];
    s32 flags;
    u8 pad81C[0x1C];
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(char) name_ptr;
    s16 x;
    s16 y;
    s8 z;
    u8 pad845[3];
    s32 render_state;
    u8 pad84C[4];
    u16 alpha;
    u16 flags2;
    u8 mtx854[0x30];
    s32 scale_x;
    s32 scale_y;
    s32 scale_z;
    F5_PTR_CELL(void) model_a;
    F5_PTR_CELL(void) model_b;
    u8 pad898[0x30];
    s32 render_state2;
    s32 render_state3;
    s32 render_state4;
    s32 render_state5;
    s32 render_state6;
    u8 pad8DC[0x0C];
    F5_PTR_CELL(void) model_c;
    F5_PTR_CELL(void) model_d;
    s32 emitter;
    u8 pad8F4[0x18];
    s32 flags3;
    s32 flags4;
    F5_PTR_CELL(void) model_e;
    s32 state;
    RadarVtx vtx[10];
    s16 index_a;
    s16 index_b;
    s16 index_c;
    u8 pad972[0x5A];
    CraftRadarTri tris[16];
    u8 padC0C[0x180];
    s16 count;
    u8 padD8E[0x0E];
    s16 index_d;
    u8 padD9E[2];
    f32 scale_a;
    f32 scale_b;
    f32 scale_c;
    f32 scale_d;
    f32 scale_e;
    f32 scale_f;
    f32 scale_g;
    u8 padDBC[8];
    F5_PTR_CELL(u8) bits_a;
    F5_PTR_CELL(u8) bits_b;
    u16 map_width;
    u16 map_height;
    s8 flags5;
    u8 padDD1[3];
} CraftRadarObj;
typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} CraftVec3f;
typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 uv_u0;
    /* 0x16 */ u16 uv_v0;
    /* 0x18 */ u16 uv_u1;
    /* 0x1A */ u16 uv_v1;
    /* 0x1C */ u16 uv_u2;
    /* 0x1E */ u16 uv_v2;
    /* 0x20 */ u8 pad_20[0x03];
    /* 0x23 */ u8 alpha;
} CraftSlice;
typedef struct {
    /* 0x000 */ u8 pad_000[0xAEC];
    /* 0xAEC */ CraftSlice slices[8];
    /* 0xC0C */ u8 pad_C0C[0x198];
    /* 0xDA4 */ f32 inv_scale_x;
    /* 0xDA8 */ f32 inv_scale_z;
} CraftRadarRotate;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CraftVec3;
typedef struct {
    u8 pad_00[0x08];
    F5_PTR_CELL(CraftVec3) pos;
    u8 pad_0C[0x0C];
    u16 flags; /* 0x18 */
} CraftEnt;
typedef struct {
    u16 offset;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} CraftSavedBlip;
typedef struct {
    u8 tex[0x800];                /* 0x000 */
    u8 pad_800[0x40C];
    CraftSavedBlip blips[64]; /* 0xC0C..0xD8B */
    s16 num_blips;                /* 0xD8C */
    u8 pad_D8E[0x16];
    f32 world_scale_x;            /* 0xDA4 */
    f32 world_scale_z;            /* 0xDA8 */
} CraftRadarBlips;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;
    u8 pad1C[0x1C];
    s32 flags;
} CraftLevelEntity;
typedef struct {
    u8 pad00[0x54];
    F5_PTR_CELL(CraftLevelEntity *) ents;
} CraftEntityList;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;
    u8 pad1C[0x10];
    s32 ent_id;
    s32 en_flag;
    s32 en_var;
    u32 en_op;
    s32 en_val;
    s32 dis_flag;
    s32 dis_var;
    u32 dis_op;
    s32 dis_val;
} Waypoint;
typedef struct {
    u8 pad00[0xD90];
    f32 scale_a;
    f32 scale_b;
    f32 scale_c;
    s16 index;
    u8 padD9E[2];
    f32 scale_d;
} CraftRadarRuleObj;
typedef struct {
    u8 r, g, b, a;
} CraftColorRGBA8;
typedef struct {
    s16 x, y, z, pad;
} ShieldVtx;
typedef struct {
    u8 pad_00[0x0E];
    s16 vtx0;
    s16 vtx1;
    u8 pad_12[0x06];
    s16 uv_u0;
    s16 pad_1A;
    s16 uv_u1;
    s16 pad_1E;
    CraftColorRGBA8 color;
} ShieldQuad;
typedef struct {
    u8 pad_000[0x8EC];
    F5_PTR_CELL(ShieldVtx) verts;
    u8 pad_8F0[0x24];
    F5_PTR_CELL(ShieldQuad) quad_start;
    s32 quad_count;
    u8 pad_91C[0xAC8 - 0x91C];
    ShieldQuad last_quad;
    u8 pad_AEC[0xD90 - 0xAEC];
    f32 angle_center;
    f32 angle_half;
    f32 alpha_scale;
    f32 pad_D9C;
    f32 timer;
} ShieldObj;
typedef struct {
    u8 pad_00[0xC];
    f32 scale_x;
    u8 pad_10[0x4];
    f32 scale_y;
} CraftSubRadar;
typedef struct {
    u8 pad_00[0x6C];
    F5_PTR_CELL(CraftSubRadar) sub;
} CraftGlobalRadar;
typedef struct {
    u8 pad_00[0xD90];
    f32 scale_a;
    u8 pad_D94[0x4];
    f32 scale_b;
} CraftArgState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CraftVec3Radar;
typedef struct {
    CraftVec3Radar pos;
    CraftVec3Radar fwd;
} CraftEntState;
typedef struct {
    u8 pad_00[0x6C];
    F5_PTR_CELL(CraftEntState) state;
} CraftPlayer;
typedef struct {
    u16 offset;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} CraftSavedBlipAlt;
typedef struct {
    f32 m[12];
} CraftMat43;
typedef struct {
    u8 tex[0x800];                /* 0x000 */
    s32 flags;                  /* 0x800 */
    u8 pad_804[0x50];
    CraftMat43 mat_src;       /* 0x854..0x883 */
    u8 pad_884[0x14];
    CraftMat43 mat_dst;       /* 0x898..0x8C7 */
    u8 pad_8C8[0x24];
    F5_PTR_CELL(void) model;                /* 0x8EC */
    u8 pad_8F0[0x2C];
    u8 data[0x2F0];            /* 0x91C */
    CraftSavedBlipAlt blips[64]; /* 0xC0C..0xD8B */
    u16 num_blips;                /* 0xD8C */
    u8 pad_D8E[0x16];
    f32 world_scale_x;            /* 0xDA4 */
    f32 world_scale_z;            /* 0xDA8 */
    u8 pad_DAC[0x10];
    s32 center_x;                 /* 0xDBC */
    s32 center_z;                 /* 0xDC0 */
} CraftRadarReset;
typedef struct {
    u8 pad0[0x800];
    F5_PTR_CELL(void) tex;
    u8 pad804[0x588];
    s16 count;
    u8 padD8E[0xE];
    s16 index;
    s32 scale_a;
    f32 scale_b;
    f32 scale_c;
    u8 padDAC[0x10];
    s32 flags;
    s32 state;
    u8 padDC4[0xC];
    u8 flags2;
} CraftRadarState;

extern CraftColorEntry k_hud_craft_color_entries[];
extern u8 k_hud_craft_color_lerp[2][4];
extern s32 g_hud_craft_actor_list_id;
extern ScreenDim g_screen_dim;
extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern u8 g_is_cutscene_active;
extern u32 g_mission_flags;
extern s32 g_hud_craft_font_index[1];
extern F5_PTR_CELL(void) g_ui_fonts[2];
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern F5_PTR_CELL(void) g_ui_icon_tex_buf;
extern F5_PTR_CELL(char) k_hud_craft_model_names[];
extern PairS8 k_hud_craft_sprite_offsets[];
extern F5_PTR_CELL(char) k_hud_craft_weapon_names[];
extern PairS8 k_hud_craft_weapon_offsets[];
extern Rgba k_hud_craft_weapon_colors[];
extern f32 g_hud_craft_fade;
extern CraftPadState g_pad_slots[];
extern CraftSaveData g_game_ctx;
extern s32 k_hud_craft_model_ps;
extern s32 k_str_ps_over_2;
extern u32 g_pause_request_flags;
extern s32 g_camera_mode;
extern u8 g_hud_craft_exit_clear_flag;
extern u8 g_hud_craft_exit_set_flag;
extern u8 g_pause_restores_hud_bit;
extern MenuItem k_hud_craft_menu_page_0[];
extern MenuItem k_hud_craft_menu_page_1[];
extern MenuItem k_hud_craft_menu_page_2[];
extern MenuItem k_hud_craft_menu_page_3[];
extern u16 g_hud_craft_saved_pad_buttons[];
extern f32 g_hud_craft_light_anim_t;
extern u32 g_game_state_flags[];
extern u8 g_speech_volume;
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(void) g_ui_text_slots;
extern u8 k_hud_craft_objective_names[][4];
extern LightStruct g_hud_craft_light;
extern u8 g_has_heightmap_terrain;
extern s32 g_hud_craft_radar_map_stride;
extern s32 g_hud_craft_radar_map_height;
extern F5_PTR_CELL(void) g_world_sector;
extern s32 k_hud_craft_radar_model;
extern F5_PTR_CELL(CraftTexMat) texmat_table;
extern F5_PTR_CELL(CraftInstRec) inst_rec_tbl;
extern f32 g_hud_craft_radar_blink_t;
extern s32 g_hud_craft_radar_blink_phase;
extern s32 g_hud_craft_radar_blink_enable;
extern f32 g_hud_craft_radar_distance_near;
extern f32 g_hud_craft_radar_distance_far;
extern s32 g_entity_type_lists[];
extern u8 k_hud_craft_radar_rules[];
extern s32 g_script_vars[];
extern u32 g_script_flags[];
extern F5_PTR_CELL(CraftEntityList) g_level_data;
extern s16 g_hud_craft_waypoint_count;

extern f32 __cosf(f32);
extern f32 sinf(f32);
extern f32 hud_target_charge_scale(s32);
extern s16 boot_display_dim_get_s16(s32);
extern void hob_inst_destroy(void *);
extern s32 actor_list_add(s32, void *);
extern void model_asset_load_by_name(char *);
extern s32 tex_load_pack(char *, char *, void *, s32, s32);
extern void ui_fonts_load(s32, s32, s32);
extern void ui_icon_texture_load_file(char *, s32, s32, s32, s32, s32);
extern s32 fx_rand_int(void);
extern void heap_free(void *);
extern s32 sprintf(char *, const char *, ...);
extern void sndVolume(s32, s32, s32);
extern void sndFXStartEx(s32, s32, s32, s32);
extern void sndFXAssignVolGroup2FXId(s32, s32);
extern void level_request_exit(s32);
extern void *hob_inst_create(void *, s32);
extern void *hob_inst_find_tag_by_name(void *, void *, s32);
extern void player_craft_sync_option_flags(void *, s32);
extern void ui_text_slots_alloc(s32, CraftMenuSlot *);
extern void ui_text_slots_free(void);
extern void save_options_commit(void);
extern void audio_options_apply(void);
extern f32 __sinf(f32);
extern char *string_table_get(s32);
extern void ui_text_layout(s32, char *, f32, s32);
extern F5_RET_ABI(u16, s32) screen_get_width(void);
extern void *ui_text_slots_build_list(void);
extern f32 vec3_normalize(Vec3f *);
extern void matrix_scale_init(void *, f32, f32, f32);
extern s32 hob_inst_get_hardpoint(void *, const char *, s32, void *, void *, s32);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void drive_trig_pair_step(void *, Vec3f *, f32);
extern void quat_to_matrix_convert_b(void *, void *);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void hob_inst_enqueue_draw(void *, void *, s32, s32);
extern void logo_float_table_fill(Vec3f *, f32);
extern s32 actor_create(void *, s32, s32, s32);
extern void node_pending_pair_clear(void *);
extern u16 tex_desc_relay(void *, void *);
extern void c_memcpy(void *, void *, s32);
extern void mem_zero_dcache(void *, s32);
extern char *strcpy(char *, const char *);
extern u8 *asset_load_file(char *, s32);
extern f32 float_fmod_wrap(f32, f32);
extern f32 fsin(f32);
extern f32 fcos(f32);
extern s32 actor_list_iter_begin(s32, s32 *);
extern s32 actor_list_iter_next(s32 *);
extern f32 math_scalar_util_1(f32, f32);
extern Vec3f *actor_get_pose(s32);
extern s32 ai_difficulty_to_index(s32);
extern f32 math_scalar_util(f32);
void hud_craft_pause_init(CraftPauseMenu *craft, f32 dt);
void hud_craft_pause_render(CraftRenderCtx *viewport, CraftPauseMenuAlt *menu);
f32 hud_craft_player_bit(u32 player_idx);
void hud_craft_actor_message(void);
CraftRadarObj *hud_craft_radar_assets_init(F5_PTR_CELL(void) *out_node, F5_PTR_CELL(void) *out_mtx);
f32 hud_craft_arg_eval(CraftArgState *craft);
void hud_craft_radar_reset(CraftRadarReset *radar);
void hud_craft_radar_clear(void);
void hud_craft_radar_emit_update(ShieldObj *radar, f32 dt);
void hud_craft_mem_copy(u8 *dst, u8 *src);

const char k_str_ov_ovstap2[12] = "ov/ovstap2";
const char k_str_ov_ovgian2[12] = "ov/ovgian2";
const char k_str_ov_ovflash2[12] = "ov/ovflash2";
const char k_str_ov_ovstarf2[12] = "ov/ovstarf2";
const char k_str_ov_ovtfgun2[12] = "ov/ovtfgun2";
const char k_str_ov_ovnpc2[12] = "ov/ovnpc2";
const char k_str_ov_ovnbmbr2[12] = "ov/ovnbmbr2";
const char k_str_ov_ovaat2[12] = "ov/ovaat2";
const char k_str_ov_ovswsp2[12] = "ov/ovswsp2";
const char k_str_ov_ovsith2[12] = "ov/ovsith2";
const char k_str_ovmiss[8] = "ovmiss";
const char k_str_ovcm[8] = "ovcm";
const char k_str_ovtorp[8] = "ovtorp";
const char k_str_ovbombs[8] = "ovbombs";
const char k_str_ovion[8] = "ovion";
const char k_str_ovhomer[8] = "ovhomer";
const char k_str_ovmissa[8] = "ovmissa";
const char k_str_ovabombs[12] = "ovabombs";
const char k_str_ovsithw[8] = "ovsithw";

extern F5Ptr32 g_player_ship;
extern u8 g_player_craft_mgr[];
extern s32 tex_load_single(void *, void *, u32);
extern void *heap_alloc(u32, u16);
extern void *name_table_entry_walk(void *, void *);
extern u8 g_hud_craft_fade_color[];
extern u8 g_mission_objectives[];
extern F5Ptr32 g_hud_craft_actor_id;
extern s32 actor_send_msg(u32, s32, s32);
extern F5Ptr32 g_terrain_state;
extern F5_PTR_CELL(void) g_hud_craft_radar_obj;
extern void *actor_get_entry(u32);
extern F5_PTR_CELL(Waypoint) g_hud_craft_waypoint_ptrs[];

void hud_craft_gauge_update(CraftHudGauge *craft, f32 dt) {
    f32 shield_ratio;
    f32 frac;
    CraftColorEntry *entry;

    shield_ratio = hud_craft_player_bit(craft->value);
    if (shield_ratio < 0.25f) {
        frac = (0.25f - shield_ratio) * 4.0f;
        entry = &k_hud_craft_color_entries[3];
    } else if (shield_ratio > 1.0f) {
        f32 t = (shield_ratio - 1.0f) / (1.1f - 1.0f);
        t = !(t < 1.0f) ? 1.0f : t;
        entry = &k_hud_craft_color_entries[0];
        craft->offset = shield_ratio;
        frac = 1.0f - t;
    } else {
        s32 idx;
        frac = (1.0f - shield_ratio) * 4.0f;
        idx = (s32)frac;
        entry = &k_hud_craft_color_entries[1 + idx];
        frac -= (f32)idx;
    }

    if (shield_ratio < craft->offset) {
        craft->scale_y = 1.0f;
    }
    craft->offset = shield_ratio;

    craft->col.r = (u8)(u32)((f32)entry[0].r + (f32)(entry[1].r - entry[0].r) * frac);
    craft->col.g = (u8)(u32)((f32)entry[0].g + (f32)(entry[1].g - entry[0].g) * frac);
    craft->col.b = (u8)(u32)((f32)entry[0].b + (f32)(entry[1].b - entry[0].b) * frac);
    craft->col.a = 0xB9;

    if (shield_ratio < 0.25f) {
        f32 c = __cosf(2.0f * (craft->scale_x * PI_F));
        craft->col.a = (u8)(u32)((c * (f32)craft->col.a + (f32)craft->col.a) * 0.5f);
        frac = (2.0f * frac) * dt;
        craft->scale_x += frac + dt;
    }

    if (craft->scale_y > 0.0f) {
        f32 c;
        frac = (sinf(2.0f * (2.0f * craft->scale_y * PI_F) - HALF_PI_F) + 1.0f) * 0.5f;
        craft->col.r += (u8)(u32)((f32)(0xFF - craft->col.r) * frac);
        craft->col.g += (u8)(u32)((f32)(0xFF - craft->col.g) * frac);
        craft->col.b += (u8)(u32)((f32)(0xFF - craft->col.b) * frac);
        c = __cosf(2.0f * (2.0f * craft->scale_y * PI_F));
        craft->col.a = (u8)(u32)((c * (f32)craft->col.a + (f32)craft->col.a) * 0.5f);
        craft->scale_y -= dt;
        if (craft->scale_y < 0.0f) {
            craft->scale_y = 0.0f;
        }
    }

    craft->col2 = craft->col;
}

void hud_craft_charge_scale(CraftChargeScale *hud) {

    f32 charge;

    if (F5_PTR(CraftSlotWeaponInfo, g_player_ship) != NULL && F5_PTR(CraftSlotWeaponInfo, g_player_ship)->secondary_weapon == 1) {
        charge = hud_target_charge_scale(0);
        hud->color_a.r = (u8)((f32)k_hud_craft_color_lerp[0][0] + ((f32)(k_hud_craft_color_lerp[1][0] - k_hud_craft_color_lerp[0][0]) * charge));
        hud->color_a.g = (u8)((f32)k_hud_craft_color_lerp[0][1] + ((f32)(k_hud_craft_color_lerp[1][1] - k_hud_craft_color_lerp[0][1]) * charge));
        hud->color_a.b = (u8)((f32)k_hud_craft_color_lerp[0][2] + ((f32)(k_hud_craft_color_lerp[1][2] - k_hud_craft_color_lerp[0][2]) * charge));
        hud->color_b = hud->color_a;
    }
}

static __inline__ s32 get_player_flags(void) {

    return ((CraftPlayerMgrSlot *)g_player_craft_mgr)->flags;
}

void hud_craft_sprite_init(CraftHudState *hud) {

    s32 mode;
    s8 color_idx;
    s8 icon_idx;
    CraftSlotWeaponInfo *ship;

    mode = F5_PTR_GET(((CraftPlayerMgrSlot *)g_player_craft_mgr)->ship, CraftSlotWeaponInfo)->secondary_weapon;
    switch (mode) {
    case SEC_WPN_TORPEDO:
        if ((get_player_flags() >> 2) & 1) {
            icon_idx = 6;
            color_idx = 1;
        } else {
            icon_idx = 0;
            color_idx = 0;
        }
        break;
    case SEC_WPN_ION_PULSE:
        icon_idx = 1;
        color_idx = (get_player_flags() >> 8) & 1;
        break;
    case SEC_WPN_ION_HOMING:
        icon_idx = 1;
        color_idx = 2;
        break;
    case SEC_WPN_MISSILE: {
        s32 flags = get_player_flags();
        s32 bit = (flags >> 7) & 1;
        s8 missile_color;
        icon_idx = 2;
        if (bit != 0) {
            icon_idx = 5;
        }
        missile_color = 1;
        if (!((flags >> 3) & 1)) {
            missile_color = bit * 2;
        }
        color_idx = missile_color;
        break;
    }
    case SEC_WPN_SEEKER_TORPEDO:
    case SEC_WPN_SEEKER_MISSILE:
        icon_idx = 5;
        color_idx = 2;
        break;
    case SEC_WPN_BOMB:
    case SEC_WPN_CLUSTER_BOMB: {
        s32 bit = (get_player_flags() >> 4) & 1;
        icon_idx = 3;
        if (bit != 0) {
            icon_idx = 7;
        }
        color_idx = bit != 0;
        break;
    }
    case SEC_WPN_STAP_CHARGE:
        icon_idx = 4;
        color_idx = 0;
        break;
    default:
        icon_idx = 0;
        color_idx = 0;
        break;
    }
    ship = F5_PTR_GET(((CraftPlayerMgrSlot *)g_player_craft_mgr)->ship, CraftSlotWeaponInfo);
    if (ship != NULL && ship->craft_type == CRAFT_SITH_INFILTRATOR) {
        icon_idx = 8;
    }
    hud->weaponIcon = icon_idx;
    hud->weaponColor = color_idx;
}

static __inline__ CraftPlayerCraft *get_player_craft_slot(CraftPlayerCraftMgr *g, s32 idx) {
    if ((u32)idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->slots[idx], CraftPlayerCraft);
}

static __inline__ f32 my_floorf(f32 x) {
    s32 i = (s32)x;
    if (x != (f32)i) {
        if (x > 0.0f) {
            return (f32)i;
        }
        return (f32)(i - 1);
    }
    return x;
}

static __inline__ f32 my_floorf_z(f32 x, f32 z0) {
    s32 i = (s32)x;
    if (x != (f32)i) {
        if (x > z0) {
            return (f32)i;
        }
        return (f32)(i - 1);
    }
    return x;
}

static __inline__ f32 round_f32(f32 x) {
    return (f32)((x >= 0.0f) ? (s32)((f64)x + 0.5) : -(s32)(0.5 - (f64)x));
}

#define init_hud_sprite_c(hud, idx, tex_, x_, y_, scale_) \
    { \
        CraftHudSprite *_sprite = &(hud)->sprites[idx]; \
        f32 _sx = (f32)boot_display_dim_get_s16(0) / 320.0f; \
        f32 _sy = (f32)boot_display_dim_get_s16(1) / 448.0f; \
        F5_PTR_SET(_sprite->next, void, NULL); \
        _sprite->h = 1; \
        _sprite->w = 1; \
        F5_PTR_SET(_sprite->tex, void, (tex_)); \
        F5_PTR_SET(_sprite->texture, void, 0); \
        _sprite->flags = 0; \
        _sprite->z = 0.0f; \
        _sprite->sx = _sx * (scale_); \
        _sprite->sy = _sy * (scale_); \
        _sprite->x = _sx * (x_); \
        _sprite->y = _sy * (y_); \
        (hud)->colors[idx].r = (hud)->colors[idx].g = (hud)->colors[idx].b = (hud)->colors[idx].a = 0xFF; \
    }
static __inline__ void init_hud_sprite_cyx(CraftHudState *hud, s32 idx, void *tex, f32 x, f32 y, f32 scale) {
    CraftHudSprite *sprite = &hud->sprites[idx];
    f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
    f32 sy = (f32)boot_display_dim_get_s16(1) / 448.0f;
    F5_PTR_SET(sprite->next, void, NULL);
    sprite->h = 1;
    sprite->w = 1;
    F5_PTR_SET(sprite->tex, void, tex);
    F5_PTR_SET(sprite->texture, void, 0);
    sprite->flags = 0;
    sprite->z = 0.0f;
    sprite->sx = sx * scale;
    sprite->sy = sy * scale;
    sprite->y = sy * y;
    sprite->x = sx * x;
    hud->colors[idx].r = hud->colors[idx].g = hud->colors[idx].b = hud->colors[idx].a = 0xFF;
}

static __inline__ void init_hud_sprite_f(CraftHudState *hud, s32 idx, void *tex, f32 x, f32 y, f32 scale, s32 flags) {
    CraftHudSprite *sprite = &hud->sprites[idx];
    f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
    s32 h = boot_display_dim_get_s16(1);
    f32 sy;
    f32 sc;
    F5_PTR_SET(sprite->next, void, NULL);
    sprite->h = 1;
    sprite->w = 1;
    F5_PTR_SET(sprite->tex, void, tex);
    F5_PTR_SET(sprite->texture, void, 0);
    sprite->flags = 0;
    sprite->x = x;
    sprite->y = y;
    sprite->z = 0.0f;
    sc = scale;
    sprite->sy = sc;
    sprite->sx = sc;
    sy = (f32)h / 448.0f;
    if ((flags ^ 1) != 0) {
        sprite->sx = sx * sc;
        sprite->sy = sy * sc;
    }
    if (!(flags & 2)) {
        sprite->x *= sx;
        sprite->y *= sy;
    }
    hud->colors[idx].r = hud->colors[idx].g = hud->colors[idx].b = hud->colors[idx].a = 0xFF;
}

static __inline__ void init_hud_sprite_fz(CraftHudState *hud, s32 idx, void *tex, s32 z_int, f32 scale, s32 flags) {
    CraftHudSprite *sprite = &hud->sprites[idx];
    f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
    s32 h = boot_display_dim_get_s16(1);
    f32 sy;
    f32 sc;
    f32 z0;
    F5_PTR_SET(sprite->next, void, NULL);
    sprite->h = 1;
    sprite->w = 1;
    F5_PTR_SET(sprite->tex, void, tex);
    F5_PTR_SET(sprite->texture, void, 0);
    sprite->flags = 0;
    z0 = (f32)z_int;
    sprite->x = z0;
    sprite->y = z0;
    sprite->z = z0;
    sc = scale;
    sprite->sy = sc;
    sprite->sx = sc;
    sy = (f32)h / 448.0f;
    if ((flags ^ 1) != 0) {
        sprite->sx = sx * sc;
        sprite->sy = sy * sc;
    }
    if (!(flags & 2)) {
        sprite->x *= sx;
        sprite->y *= sy;
    }
    hud->colors[idx].r = hud->colors[idx].g = hud->colors[idx].b = hud->colors[idx].a = 0xFF;
}

static __inline__ f32 init_hud_sprite_f0(CraftHudState *hud, s32 idx, void *tex, f32 scale, s32 flags) {
    CraftHudSprite *sprite = &hud->sprites[idx];
    f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
    s32 h = boot_display_dim_get_s16(1);
    f32 z0 = 0.0f;
    f32 sy;
    f32 sc;
    F5_PTR_SET(sprite->tex, void, tex);
    F5_PTR_SET(sprite->next, void, NULL);
    sprite->h = 1;
    sprite->w = 1;
    F5_PTR_SET(sprite->texture, void, 0);
    sprite->flags = 0;
    sprite->x = z0;
    sprite->y = z0;
    sprite->z = z0;
    sc = scale;
    sprite->sy = sc;
    sprite->sx = sc;
    sy = (f32)h / 448.0f;
    if ((flags ^ 1) != 0) {
        sprite->sx = sx * sc;
        sprite->sy = sy * sc;
    }
    if (!(flags & 2)) {
        sprite->x *= sx;
        sprite->y *= sy;
    }
    hud->colors[idx].r = hud->colors[idx].g = hud->colors[idx].b = hud->colors[idx].a = 0xFF;
    return z0;
}

static __inline__ void init_hud_sprite_trunc(CraftHudState *hud, s32 idx, void *tex, f32 x, f32 y, s32 flags) {
    CraftHudSprite *sprite = &hud->sprites[idx];
    f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
    s32 h = boot_display_dim_get_s16(1);
    f32 sy;
    F5_PTR_SET(sprite->tex, void, tex);
    F5_PTR_SET(sprite->next, void, NULL);
    sprite->h = 1;
    sprite->w = 1;
    F5_PTR_SET(sprite->texture, void, 0);
    sprite->flags = 0;
    sprite->x = (f32)(s16)x;
    sprite->y = (f32)(s16)y;
    sprite->z = 0.0f;
    sprite->sy = 0.7f;
    sprite->sx = 0.7f;
    sy = (f32)h / 448.0f;
    if ((flags ^ 1) != 0) {
        sprite->sx = sx * 0.7f;
        sprite->sy = sy * 0.7f;
    }
    if (!(flags & 2)) {
        sprite->x *= sx;
        sprite->y *= sy;
    }
    hud->colors[idx].r = hud->colors[idx].g = hud->colors[idx].b = hud->colors[idx].a = 0xFF;
}

s32 hud_craft_actor_handler(CraftHudOwner *actor_obj, u16 msg_id, void *event_data) {

    char name_buf[0x40];
    union {
        CraftHudState s;
        u8 raw[0x840];
    } probe_hud;
    s32 radar_mtx_out;
    s32 no_scale;
    f32 zero_x;
    f32 zero_y;
    CraftHudState *hud = F5_PTR_GET(actor_obj->hud, CraftHudState);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        char *namebuf;
        f32 sx_craft;
        f32 sy_craft;
        s8 xoff;
        u16 wtex;

        F5_PTR_SET(actor_obj->hud, CraftHudState, hud = heap_alloc(0x814, 0));
        hud->playerSlot = 0;
        hud->haloAlpha = 1.0f;

        {
            CraftHudSprite *sprite = &hud->sprites[0];
            f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
            f32 sy = (f32)boot_display_dim_get_s16(1) / 448.0f;
            f32 z = 0.0f;
            sprite->flags = 0;
            *(u32 *)&sprite->next = 0;
            sprite->h = 1;
            sprite->w = 1;
            F5_PTR_SET(sprite->tex, void, &hud->tex_wp);
            F5_PTR_SET(sprite->texture, void, 0);
            sprite->z = z;
            sprite->sx = sx * 1.0f;
            sprite->sy = sy * 1.0f;
            sprite->x = sx * z;
            sprite->y = sy * z;
            hud->colors[0].r = hud->colors[0].g = hud->colors[0].b = hud->colors[0].a = 0xFF;
        }
        hud->sprites[0].flags |= HUD_SPRITE_FLAG_NORMAL;
        ((Rgba *)g_hud_craft_fade_color)->a = 0;
        ((Rgba *)g_hud_craft_fade_color)->b = 0;
        ((Rgba *)g_hud_craft_fade_color)->g = 0;
        ((Rgba *)g_hud_craft_fade_color)->r = 0;
        hud->fadeVal = 0.0f;
        hud->fadeSpeed = 0.0f;

        namebuf = name_buf;
        if ("ov/ovradar2" != NULL) {
            name_table_entry_walk(namebuf, "ov/ovradar2");
        }
        tex_load_pack(namebuf, NULL, hud->tex_radar, 0, 0);

        init_hud_sprite_c(hud, 6, hud->tex_radar, 76.0f, -200.0f, 1.0f);
        hud->sprites[6].x = round_f32(hud->sprites[6].x);
        hud->colors[6].r = 0xA0;
        hud->colors[6].g = 0xBF;
        hud->colors[6].b = 0xF3;
        hud->colors[6].a = 0xFF;
        hud->sprites[6].flags |= HUD_SPRITE_FLAG_NORMAL;

        init_hud_sprite_c(hud, 10, hud->tex_radar, 108.0f, -200.0f, 1.0f);
        hud->sprites[10].x = round_f32(hud->sprites[10].x);
        hud->sprites[10].flags |= HUD_SPRITE_FLAG_MIRROR_X;
        hud->colors[10] = hud->colors[6];

        init_hud_sprite_c(hud, 7, &hud->tex_player_id, 106.0f, -136.0f, 1.0f);
        hud->tex_player_id = tex_load_single("ov/ov_player_id", 0, 0);
        hud->colors[7].r = 0x1F;
        hud->colors[7].g = 0xA5;
        hud->colors[7].b = 0x0C;
        hud->sprites[7].flags |= HUD_SPRITE_FLAG_NORMAL;
        hud->sprites[7].sy *= 2.0f;

        init_hud_sprite_c(hud, 5, &hud->tex_radarhalo, 92.0f, -197.0f, 1.0f);
        hud->tex_radarhalo = tex_load_single("ov/ovradarhalo", 0, 0);
        hud->sprites[5].flags |= HUD_SPRITE_FLAG_NORMAL;
        hud->colors[5].r = (u8)(u32)(hud->haloAlpha * 255.0f);
        hud->colors[5].g = (u8)(u32)(hud->haloAlpha * 255.0f);
        hud->colors[5].b = (u8)(u32)(hud->haloAlpha * 255.0f);
        hud->colors[5].a = (u8)(u32)(hud->haloAlpha * 255.0f);

        init_hud_sprite_cyx(hud, 11, &hud->tex_ih1, -132.0f, -200.0f, 1.0f);
        hud->tex_ih1 = tex_load_single("ov/ovih1", 0, 0);
        hud->colors[11].r = 0x1F;
        hud->colors[11].g = 0xA5;
        hud->colors[11].b = 0x0C;
        hud->sprites[11].flags |= HUD_SPRITE_FLAG_NORMAL;

        init_hud_sprite_c(hud, 12, &hud->tex_ih2, -100.0f, -200.0f, 1.0f);
        hud->tex_ih2 = tex_load_single("ov/ovih2", 0, 0);
        hud->colors[12].r = 0x1F;
        hud->colors[12].g = 0xA5;
        hud->colors[12].b = 0x0C;
        hud->sprites[12].flags |= HUD_SPRITE_FLAG_NORMAL;

        init_hud_sprite_c(hud, 13, &hud->tex_ih3, -100.0f, -200.0f, 1.0f);
        hud->tex_ih3 = tex_load_single("ov/ovih3", 0, 0);
        hud->colors[13].r = 0x1F;
        hud->colors[13].g = 0xA5;
        hud->colors[13].b = 0x0C;
        hud->sprites[13].flags |= HUD_SPRITE_FLAG_NORMAL;

        F5_PTR_SET(hud->flags2, void, hud_craft_radar_assets_init(&hud->color, &radar_mtx_out));
        F5_PTR_SET(hud->texture, void, heap_alloc(0x1000, 0));
        F5_PTR_SET(g_ui_icon_tex_buf, void, F5_PTR_GET(hud->texture, void));
        hud->tex_slots[0] = INVALID_IDX_U16;
        hud->tex_slots[1] = INVALID_IDX_U16;
        hud->tex_slots[2] = INVALID_IDX_U16;
        F5_PTR_SET(g_ui_string_table_offsets, u16, hud->tex_slots);

        {
            CraftPlayerCraft *pc = get_player_craft_slot(((CraftPlayerCraftMgr *)g_player_craft_mgr), hud->playerSlot);
            do {
                hud->craftIdx = pc->craftIdx;
                name_table_entry_walk(name_buf, F5_PTR_GET(k_hud_craft_model_names[hud->craftIdx], char));
                no_scale = 0;
            } while (0);
        }
        zero_y = 0.0f;
        sx_craft = (f32)(s32)g_screen_dim.w / 400.0f;
        sy_craft = (f32)(s32)g_screen_dim.h / 448.0f;
        ui_icon_texture_load_file(name_buf, 1, 1, 0, 0, 0x400);
        hud->tex_craft = F5_PTR_GET(g_ui_string_table_offsets, u16)[0];

        {
            CraftHudSprite *sprite = &hud->sprites[2];
            f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
            f32 sy = (f32)boot_display_dim_get_s16(1) / 448.0f;
            F5_PTR_SET(sprite->next, void, NULL);
            sprite->h = 1;
            sprite->w = 1;
            F5_PTR_SET(sprite->tex, void, &hud->tex_craft);
            F5_PTR_SET(sprite->texture, void, 0);
            sprite->flags = 0;
            sprite->z = 0.0f;
            sprite->sx = sx * 0.7f;
            sprite->sy = sy * 0.7f;
            sprite->x = sx * zero_y;
            sprite->y = sy * zero_y;
            hud->colors[2].r = hud->colors[2].g = hud->colors[2].b = hud->colors[2].a = 0xFF;
        }
        hud->sprites[2].x = hud->sprites[11].x + (f32)k_hud_craft_sprite_offsets[hud->craftIdx].x * sx_craft;
        hud->sprites[2].y = hud->sprites[11].y + (f32)k_hud_craft_sprite_offsets[hud->craftIdx].y * sy_craft;
        zero_x = zero_y;
        hud->sprites[2].x = my_floorf(hud->sprites[2].x);
        hud->sprites[2].y = my_floorf(hud->sprites[2].y);
        if (g_is_low_ram_4mb != 0) {
            hud->sprites[2].x += 1.0f;
        }
        hud->sprites[2].flags |= HUD_SPRITE_FLAG_NORMAL;

        init_hud_sprite_trunc(hud, 8, &hud->tex_craft, zero_x, zero_y, no_scale != 0);
        hud->sprites[8].flags |= HUD_SPRITE_FLAG_MIRROR_X;
        hud->sprites[8].x = my_floorf(hud->sprites[2].x + hud->sprites[2].sx * 16.0f);
        hud->sprites[8].y = hud->sprites[2].y;
        if (g_is_low_ram_4mb != 0) {
            hud->sprites[8].x += 1.0f;
        }

        if ("ov/ovsecfont" != NULL) {
            name_table_entry_walk(namebuf, "ov/ovsecfont");
        }
        tex_load_pack(name_buf, "ovsecfont", hud->secfont, 0, 0);

        {
            CraftHudSprite *sprite = &hud->sprites[1];
            f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
            s32 h = boot_display_dim_get_s16(1);
            f32 sy;
            f32 sc;
            F5_PTR_SET(sprite->tex, void, hud->secfont);
            F5_PTR_SET(sprite->next, void, NULL);
            sprite->h = 1;
            sprite->w = 1;
            sprite->flags = 0;
            F5_PTR_SET(sprite->texture, void, 0);
            sprite->x = -120.0f;
            sprite->y = -178.0f;
            sprite->z = 0.0f;
            sc = 0.5f;
            sprite->sy = sc;
            sprite->sx = sc;
            sy = (f32)h / 448.0f;
            if (((no_scale != 0) ^ 1) != 0) {
                sprite->sx = sx * sc;
                sprite->sy = sy * sc;
            }
            if (!((no_scale != 0) & 2)) {
                sprite->x *= sx;
                sprite->y *= sy;
            }
            hud->colors[1].r = hud->colors[1].g = hud->colors[1].b = hud->colors[1].a = 0xFF;
        }
        hud->sprites[1].flags |= HUD_SPRITE_FLAG_NORMAL;
        hud->colors[1].a = 0x64;

        {
            s32 dim = 1;
            CraftHudSprite *sprite = &hud->sprites[3];
            f32 sx = (f32)boot_display_dim_get_s16(0) / 320.0f;
            f32 sy = (f32)boot_display_dim_get_s16(1) / 448.0f;
            sprite->h = dim;
            sprite->w = dim;
            sprite->flags = 0;
            F5_PTR_SET(sprite->next, void, NULL);
            F5_PTR_SET(sprite->tex, void, &hud->tex_ammo_tens);
            F5_PTR_SET(sprite->texture, void, 0);
            sprite->z = 0.0f;
            sprite->sx = sx * 0.5f;
            sprite->sy = sy * 0.5f;
            sprite->x = sx * -93.0f;
            sprite->y = sy * -152.0f;
            hud->colors[3].r = hud->colors[3].g = hud->colors[3].b = hud->colors[3].a = 0xFF;
        }
        hud->scale_x = 8;
        hud->x = 0;
        hud->scale_y = 0;
        hud->y = 0;
        hud->sprites[3].flags |= HUD_SPRITE_FLAG_NORMAL;
        hud->colors[3].a = 0xFF;
        hud->colors[3].r = 0xF0;
        hud->colors[3].g = 0xF0;
        hud->colors[3].b = 0xF0;

        no_scale = 0;
        hud_craft_sprite_init(hud);
        sprintf(name_buf, "ov/%s", F5_PTR_GET(k_hud_craft_weapon_names[hud->weaponIcon], char));
        if (hud->weaponIcon == 5) {
            ui_icon_texture_load_file(name_buf, 1, 1, 2, 2, 0x400);
            hud->tex_weapon = F5_PTR_GET(g_ui_string_table_offsets, u16)[2];
        } else {
            ui_icon_texture_load_file(name_buf, 1, 1, 1, 1, 0x400);
            hud->tex_weapon = F5_PTR_GET(g_ui_string_table_offsets, u16)[1];
        }

        init_hud_sprite_f(hud, 4, &hud->tex_weapon, -97.0f, -194.0f, 0.44f, no_scale != 0);
        hud->sprites[4].flags |= HUD_SPRITE_FLAG_NORMAL;
        hud->colors[4] = k_hud_craft_weapon_colors[hud->weaponColor];
        hud->sprites[4].x = my_floorf(hud->sprites[4].x);
        hud->sprites[4].y = my_floorf(hud->sprites[4].y) + 1.0f;
        if (g_is_low_ram_4mb != 0) {
            hud->sprites[4].x += (f32)k_hud_craft_weapon_offsets[hud->weaponIcon].x;
        } else {
            hud->sprites[4].x += (f32)k_hud_craft_weapon_offsets[hud->weaponIcon].y;
        }

        init_hud_sprite_f(hud, 9, &hud->tex_weapon, -90.0f, -194.0f, 0.44f, no_scale != 0);
        hud->sprites[9].flags |= HUD_SPRITE_FLAG_MIRROR_X;
        hud->colors[9] = k_hud_craft_weapon_colors[hud->weaponColor];
        hud->sprites[9].x = my_floorf(hud->sprites[9].x);
        hud->alpha = 0;
        hud->render_state = 0;
        hud->sprites[9].y = hud->sprites[4].y;
        hud->scale = 1.0f;

        model_asset_load_by_name("ps");
        model_asset_load_by_name("ps_over");
        F5_PTR_SET(hud->model_a, void, NULL);
        F5_PTR_SET(hud->model_b, void, NULL);
        hud->state = 0;
        hud->model_count = 0;
        ui_fonts_load(0, 1, g_is_low_ram_4mb == 0);
        hud->emitter = 0;
        hud->active = 0;
        hud->tex_wb = tex_load_single("ov/ov_wb", 0, 0);
        hud->tex_wp = tex_load_single("ov/ov_wp", 0, 0);
        g_hud_craft_fade = 1.0f;
        actor_list_add(g_hud_craft_actor_list_id, actor_obj);
        hud->playerSlot = 0;
        break;
    }
    case ACTOR_MSG_HUD_RESET: {
        s32 idx = g_hud_craft_font_index[0];
        hud->alpha = 0;
        hud->render_state = 0;
        hud->render_state2 = 0;
        hud->render_state3 = 0;
        F5_PTR_SET(hud->sprites[1].tex, void, &hud->secfont[idx]);
        break;
    }
    case ACTOR_MSG_DAMAGE:
        hud->fadeVal = 1.0f;
        hud->fadeSpeed = *(f32 *)event_data;
        hud->emitter_active = fx_rand_int() & 1;
        break;
    case ACTOR_MSG_FREE: {
        void *model_a = F5_PTR_GET(hud->model_a, void);
        void *model_b;
        void *tex_buf;
        if (model_a != NULL) {
            hob_inst_destroy(model_a);
        }
        model_b = F5_PTR_GET(hud->model_b, void);
        F5_PTR_SET(hud->model_a, void, NULL);
        if (model_b != NULL) {
            hob_inst_destroy(model_b);
        }
        F5_PTR_SET(hud->model_b, void, NULL);
        hud->state = 0;
        hud->model_count = 0;
        heap_free(F5_PTR_GET(hud->flags2, void));
        if (F5_PTR_GET(g_ui_fonts[0], void) != NULL) {
            heap_free(F5_PTR_GET(g_ui_fonts[0], void));
        }
        F5_PTR_SET(g_ui_fonts[0], void, NULL);
        if (F5_PTR_GET(g_ui_fonts[1], void) != NULL) {
            heap_free(F5_PTR_GET(g_ui_fonts[1], void));
        }
        tex_buf = F5_PTR_GET(hud->texture, void);
        F5_PTR_SET(g_ui_fonts[1], void, NULL);
        if (tex_buf != NULL) {
            heap_free(tex_buf);
            F5_PTR_SET(hud->texture, void, NULL);
        }
        break;
    }
    case ACTOR_MSG_UPDATE: {
        u16 dt256 = (u16)(u32)(*(f32 *)event_data * 256.0f);
        f32 sy_craft = (f32)(s32)g_screen_dim.h / 448.0f;
        f32 sx_craft = (f32)(s32)g_screen_dim.w / 400.0f;
        if (g_is_cutscene_active == 0) {
            {
                s32 craft = get_player_craft_slot(((CraftPlayerCraftMgr *)g_player_craft_mgr), hud->playerSlot)->craftIdx;
                if (hud->craftIdx != craft) {
                hud->craftIdx = get_player_craft_slot(((CraftPlayerCraftMgr *)g_player_craft_mgr), hud->playerSlot)->craftIdx;
                name_table_entry_walk(name_buf, F5_PTR_GET(k_hud_craft_model_names[hud->craftIdx], char));
                no_scale = 0;
                do {
                    ui_icon_texture_load_file(name_buf, 0, 1, 0, 0, 0x400);
                } while (0);
                hud->tex_craft = hud->tex_slots[0];

                init_hud_sprite_fz(hud, 2, &hud->tex_craft, no_scale, 0.7f, no_scale != 0);
                hud->sprites[2].flags |= HUD_SPRITE_FLAG_NORMAL;
                hud->sprites[2].x = hud->sprites[11].x + (f32)k_hud_craft_sprite_offsets[hud->craftIdx].x * sx_craft;
                hud->sprites[2].y = hud->sprites[11].y + (f32)k_hud_craft_sprite_offsets[hud->craftIdx].y * sy_craft;
                hud->sprites[2].x = my_floorf(hud->sprites[2].x);
                hud->sprites[2].y = my_floorf(hud->sprites[2].y);

                {
                    f32 z0 = init_hud_sprite_f0(hud, 8, &hud->tex_craft, 0.7f, no_scale != 0);
                    hud->sprites[8].flags |= HUD_SPRITE_FLAG_MIRROR_X;
                    hud->sprites[8].y = hud->sprites[2].y;
                    hud->sprites[8].x = hud->sprites[2].x + hud->sprites[2].sx * 16.0f;
                    hud->sprites[8].x = my_floorf_z(hud->sprites[8].x, z0);
                    if (g_is_low_ram_4mb != 0) {
                        hud->sprites[8].x += 1.0f;
                    }
                }
            }
            }
            hud_craft_sprite_init(&probe_hud.s);
            if (probe_hud.s.weaponColor != hud->weaponColor) {
                hud->weaponColor = probe_hud.s.weaponColor;
                hud->colors[4] = k_hud_craft_weapon_colors[hud->weaponColor];
                hud->colors[9] = k_hud_craft_weapon_colors[hud->weaponColor];
            }
            if (probe_hud.s.weaponIcon != hud->weaponIcon) {
                u16 wtex;
                s8 xoff;
                hud->weaponIcon = probe_hud.s.weaponIcon;
                sprintf(name_buf, "ov/%s", F5_PTR_GET(k_hud_craft_weapon_names[hud->weaponIcon], char));
                no_scale = 0;
                if (hud->weaponIcon == 5) {
                    ui_icon_texture_load_file(name_buf, hud->tex_slots[2] == INVALID_IDX_U16, 1, 2, 2, 0x400);
                    hud->tex_weapon = hud->tex_slots[2];
                } else {
                    ui_icon_texture_load_file(name_buf, hud->tex_slots[1] == INVALID_IDX_U16, 1, 1, 1, 0x400);
                    hud->tex_weapon = hud->tex_slots[1];
                }

                init_hud_sprite_f(hud, 4, &hud->tex_weapon, -97.0f, -194.0f, 0.44f, no_scale != 0);
                hud->sprites[4].flags |= HUD_SPRITE_FLAG_NORMAL;
                hud->colors[4] = k_hud_craft_weapon_colors[hud->weaponColor];
                hud->sprites[4].x = my_floorf(hud->sprites[4].x);
                hud->sprites[4].y = my_floorf(hud->sprites[4].y) + 1.0f;
                if (g_is_low_ram_4mb != 0) {
                    hud->sprites[4].x += (f32)k_hud_craft_weapon_offsets[hud->weaponIcon].x;
                } else {
                    hud->sprites[4].x += (f32)k_hud_craft_weapon_offsets[hud->weaponIcon].y;
                }

                init_hud_sprite_f(hud, 9, &hud->tex_weapon, -90.0f, -194.0f, 0.44f, no_scale != 0);
                hud->sprites[9].flags |= HUD_SPRITE_FLAG_MIRROR_X;
                hud->colors[9] = k_hud_craft_weapon_colors[hud->weaponColor];
                {
                    f32 sx9 = my_floorf(hud->sprites[9].x);
                    hud->sprites[9].x = sx9;
                    hud->sprites[9].y = hud->sprites[4].y;
                    if (g_is_low_ram_4mb != 0) {
                        hud->sprites[9].x = sx9 + (f32)k_hud_craft_weapon_offsets[hud->weaponIcon].x;
                    } else {
                        hud->sprites[9].x = sx9 + (f32)k_hud_craft_weapon_offsets[hud->weaponIcon].y;
                    }
                }
            }
            if (g_mission_flags & (MISSION_FLAG_OBJ_ACTIVE | MISSION_FLAG_HUD_HIDDEN)) {
                g_hud_craft_fade -= 2.0f * *(f32 *)event_data;
                if (g_hud_craft_fade < 0.0f) {
                    g_hud_craft_fade = 0.0f;
                }
            } else {
                g_hud_craft_fade += 2.0f * *(f32 *)event_data;
                if (g_hud_craft_fade > 1.0f) {
                    g_hud_craft_fade = 1.0f;
                }
            }
            if (hud->alpha <= HUD_ALPHA_TIMER_MAX_ACTIVE) {
                hud->alpha += dt256;
                if (hud->alpha < HUD_ALPHA_FADE_IN_START) {
                    hud->colors[1].a = 0;
                } else if (hud->alpha < HUD_ALPHA_FADE_IN_END) {
                    hud->colors[1].a = (u8)(((s32)(hud->alpha - HUD_ALPHA_FADE_IN_START) * 0xFF) / 128);
                } else {
                    hud->alpha += dt256;
                    if (hud->alpha < HUD_ALPHA_HOLD_END) {
                        hud->colors[1].a = 0xFF;
                    } else if (hud->alpha < HUD_ALPHA_FADE_OUT_END) {
                        hud->colors[1].a = (u8)(((s32)(HUD_ALPHA_FADE_OUT_END - hud->alpha) * 0xFF) / 256);
                    } else {
                        hud->colors[1].a = 0;
                        hud->alpha = INVALID_IDX_U16_U;
                    }
                }
            }
            hud_craft_gauge_update(hud, *(f32 *)event_data);
            hud_craft_charge_scale(hud);
            if (hud->tex_radarhalo != 0) {
                hud->haloAlpha = hud_craft_arg_eval(F5_PTR_GET(hud->flags2, void));
                hud->colors[5].r = (u8)(u32)(hud->haloAlpha * 255.0f);
                hud->colors[5].g = (u8)(u32)(hud->haloAlpha * 255.0f);
                hud->colors[5].b = (u8)(u32)(hud->haloAlpha * 255.0f);
                hud->colors[5].a = (u8)(u32)(hud->haloAlpha * 255.0f);
            }
            hud_craft_pause_init(hud, *(f32 *)event_data);
            {
                s32 sw3;
                no_scale = F5_PTR_GET(get_player_craft_slot(((CraftPlayerCraftMgr *)g_player_craft_mgr), hud->playerSlot)->sub, CraftAmmoState)->ammo;
                if (no_scale >= 100) {
                    no_scale = 99;
                }
                hud->tex_ammo_tens = hud->secfont[no_scale / 10];
                hud->tex_ammo_ones = hud->secfont[no_scale % 10];
                if (no_scale < 10) {
                    F5_PTR_SET(hud->sprites[3].tex, void, &hud->tex_ammo_ones);
                } else {
                    F5_PTR_SET(hud->sprites[3].tex, void, &hud->tex_ammo_tens);
                }
                if (no_scale < 10) {
                    hud->sprites[3].w = 1;
                } else {
                    hud->sprites[3].w = 2;
                }
                do {
                    sw3 = hud->sprites[3].w;
                } while (0);
                hud->sprites[3].w = sw3;
                if (sw3 == 1) {
                    hud->sprites[3].x = ((f32)boot_display_dim_get_s16(0) * -93.84f) / 320.0f;
                } else {
                    hud->sprites[3].x = ((f32)boot_display_dim_get_s16(0) * -97.84f) / 320.0f;
                }
                hud_craft_radar_emit_update(F5_PTR_GET(hud->flags2, void), *(f32 *)event_data);
            }
        }
        if (hud->fadeVal > 0.0f) {
            hud->fadeVal -= hud->fadeSpeed * *(f32 *)event_data;
            if (hud->fadeVal <= 0.0f) {
                hud->fadeVal = (((Rgba *)g_hud_craft_fade_color)->a != 0) ? 0.001f : 0.0f;
            }
        }
        break;
    }
    case ACTOR_MSG_DRAW: {
        CraftDrawCtx *draw_ctx = (CraftDrawCtx *)event_data;
        if (g_is_cutscene_active == 0 && ((hud_craft_radar_reset(F5_PTR_GET(hud->flags2, void)), (g_mission_flags & (MISSION_FLAG_OBJ_ACTIVE | MISSION_FLAG_HUD_HIDDEN)) == 0) || !(g_hud_craft_fade <= 0.0f))) {
            s32 idx;
            CraftRadarDrawNode *node = F5_PTR_GET(hud->color, CraftRadarDrawNode);
            F5_PTR_SET(node->next, struct CraftRadarDrawNode, F5_PTR_GET(draw_ctx->radar_list_head, CraftRadarDrawNode));
            F5_PTR_SET(draw_ctx->radar_list_head, CraftRadarDrawNode, node);
            for (no_scale = 13; no_scale >= 0; no_scale--) {
                switch (no_scale) {
                case HUD_SPRITE_AMMO:
                    idx = (hud->alpha <= HUD_ALPHA_TIMER_MAX_ACTIVE) ? no_scale : -1;
                    break;
                case HUD_SPRITE_WPN_PRI:
                    idx = (hud->weaponIcon != 5) ? no_scale : -1;
                    break;
                case HUD_SPRITE_WPN_ALT:
                    idx = (hud->weaponIcon != 4) ? no_scale : -1;
                    break;
                case HUD_SPRITE_FADE_WIPE:
                    idx = -1;
                    break;
                case HUD_SPRITE_CRAFT_L:
                case HUD_SPRITE_WPN_ICON_L:
                case HUD_SPRITE_RADAR_HALO:
                case HUD_SPRITE_RADAR_L:
                case HUD_SPRITE_PLAYER_ID:
                case HUD_SPRITE_CRAFT_R:
                case HUD_SPRITE_RADAR_R:
                case HUD_SPRITE_PANEL_FRAME_1:
                case HUD_SPRITE_PANEL_FRAME_2:
                case HUD_SPRITE_PANEL_FRAME_3:
                default:
                    idx = no_scale;
                    break;
                }
                if (idx >= 0) {
                    RenderView *v;
                    void *old;
                    hud->sprites[no_scale].color.r = hud->colors[no_scale].r;
                    hud->sprites[no_scale].color.g = hud->colors[no_scale].g;
                    hud->sprites[no_scale].color.b = hud->colors[no_scale].b;
                    hud->sprites[no_scale].color.a = (u8)(u32)((f32)hud->colors[no_scale].a * g_hud_craft_fade);
                    v = F5_PTR_GET(draw_ctx->view, RenderView);
                    old = F5_PTR_GET(v->listHead, void);
                    F5_PTR_SET(v->listHead, void, &hud->sprites[idx]);
                    F5_PTR_SET(hud->sprites[idx].next, void, old);
                }
            }
        }
        if (hud->active != 0) {
            hud_craft_pause_render(draw_ctx, hud);
        }
        if (hud->fadeVal > 0.0f) {
            RenderView *v;
            u16 w;
            f32 fw;
            f32 hw;
            f32 x;
            hud->sprites[0].color = (*(Rgba *)g_hud_craft_fade_color);
            hud->sprites[0].color.a = 0xFF;
            v = F5_PTR_GET(draw_ctx->view, RenderView);
            w = *(u16 *)&v->w;
            hud->sprites[0].x = (f32)(-(s16)w / 2);
            fw = (f32)(s16)w;
            hw = (f32)((s16)w / 2);
            hud->sprites[0].y = (f32)(-v->h / 2);
            x = hw - fw * ((((Rgba *)g_hud_craft_fade_color)->a == 0) ? hud->fadeVal : (1.0f - hud->fadeVal));
            hud->sprites[0].x = x;
            if (x <= (f32)(-F5_PTR_GET(draw_ctx->view, RenderView)->w / 2 + 1)) {
                F5_PTR_SET(hud->sprites[0].tex, void, &hud->tex_wb);
            } else {
                F5_PTR_SET(hud->sprites[0].tex, void, &hud->tex_wp);
            }
            {
                RenderView *fade_view = F5_PTR_GET(draw_ctx->view, RenderView);
                s16 view_w = fade_view->w;
                void *old = F5_PTR_GET(fade_view->listHead, void);
                s16 view_h;
                F5_PTR_SET(fade_view->listHead, void, &hud->sprites[0]);
                hud->sprites[0].sx = (f32)view_w / 14.0f;
                view_h = fade_view->h;
                F5_PTR_SET(hud->sprites[0].next, void, old);
                hud->sprites[0].sy = (f32)view_h / 5.0f;
                if (g_current_level_id == LEVEL_SPECIAL_DARK) {
                    s32 nw = -view_w / 2;
                    hud->sprites[0].x = (f32)nw;
                    F5_PTR_SET(hud->sprites[0].tex, void, &hud->tex_wb);
                    hud->sprites[0].color.a = (u8)(u32)((1.0f - hud->fadeVal) * 255.0f);
                }
            }
        }
        break;
    }
    }
    return 1;
}

s32 hud_craft_menu_init(s32 pad, u32 dir) {
    s32 res = 0;

    switch (dir) {
    case HUD_MENU_DIR_UP: {
        CraftPadState *p = &g_pad_slots[pad];
        s32 v = ((f32)p->stick_y > 51.2f) | (u16)(p->button & U_JPAD);
        res = v;
        break;
    }
    case HUD_MENU_DIR_DOWN: {
        CraftPadState *p = &g_pad_slots[pad];
        s32 v = ((f32)p->stick_y < -51.2f) | (u16)(p->button & D_JPAD);
        res = v;
        break;
    }
    case HUD_MENU_DIR_LEFT: {
        CraftPadState *p = &g_pad_slots[pad];
        s32 v = ((f32)p->stick_x < -51.2f) | (u16)(p->button & L_JPAD);
        res = v;
        break;
    }
    case HUD_MENU_DIR_RIGHT: {
        CraftPadState *p = &g_pad_slots[pad];
        s32 v = ((f32)p->stick_x > 51.2f) | (u16)(p->button & R_JPAD);
        res = v;
        break;
    }
    case HUD_MENU_BTN_B: {
        CraftPadState *p = &g_pad_slots[pad];
        res = (u16)(p->button & B_BUTTON);
        break;
    }
    case HUD_MENU_BTN_START: {
        CraftPadState *p = &g_pad_slots[pad];
        res = (u16)(p->button & START_BUTTON);
        break;
    }
    case HUD_MENU_BTN_A: {
        CraftPadState *p = &g_pad_slots[pad];
        res = (u16)(p->button & A_BUTTON);
        break;
    }
    }
    return res != 0;
}

static __inline__ MenuItem *get_menu_table(u8 page) {
    return (page == 0) ? k_hud_craft_menu_page_0
         : (page == 1) ? k_hud_craft_menu_page_1
         : (page == 2) ? k_hud_craft_menu_page_2
                       : k_hud_craft_menu_page_3;
}

static __inline__ void init_slot_a(CraftMenuSlot *s) {
    s->r = s->g = s->b = s->a = 0xFF;
    s->x = 0.0f;
    s->y = 0.0f;
    s->z = 0.0f;
    s->sx = s->sy = 1.0f;
}

static __inline__ void init_slot_b(CraftMenuSlot *s) {
    s->flags_r = 0;
    s->flags = 1;
    s->w = 8;
    s->h = 0x10;
}

void hud_craft_pause_init(CraftPauseMenu *craft, f32 dt) {

    s32 i;
    if (craft->state == 0) {
        if (g_camera_mode != CAM_MODE_COCKPIT) {
            return;
        }
        g_hud_craft_light_anim_t = 0.0f;
        F5_PTR_SET(craft->slots, CraftMenuSlot, heap_alloc(16 * sizeof(CraftMenuSlot), 0));
        for (i = 0; i < 16; i++) {
            init_slot_a(&F5_PTR_GET(craft->slots, CraftMenuSlot)[i]);
            init_slot_b(&F5_PTR_GET(craft->slots, CraftMenuSlot)[i]);
            F5_PTR_GET(craft->slots, CraftMenuSlot)[i].flags_g = 0;
            F5_PTR_GET(craft->slots, CraftMenuSlot)[i].flags_b = 0;
            F5_PTR_GET(craft->slots, CraftMenuSlot)[i].flags_a = 0xFF;
            F5_PTR_GET(craft->slots, CraftMenuSlot)[i].alpha = 1;
            F5_PTR_GET(craft->slots, CraftMenuSlot)[i].flags2 = 0;
            F5_PTR_GET(craft->slots, CraftMenuSlot)[i].index = 0x12;
        }
        ui_text_slots_alloc(16, F5_PTR_GET(craft->slots, CraftMenuSlot));
        craft->state = 1;
        craft->fade = 0.0f;
        craft->anim_phase = 0.0f;
        craft->sel_idx = 0;
        craft->page = 0;
        craft->btn_held = 1;
        craft->save_delay = 0;
        craft->pulse_t = 0.0f;
        craft->anim_t = 0.0f;
        craft->repeat_timer = 0.0f;
        craft->light_ang = 0.0f;
        F5_PTR_SET(craft->model_a, void, hob_inst_create(&k_hud_craft_model_ps, 0));
        F5_PTR_SET(craft->model_b, void, hob_inst_create(&k_str_ps_over_2, 0));
        F5_PTR_SET(craft->model_count, void, hob_inst_find_tag_by_name(F5_PTR_GET(craft->model_a, void), (void *)"chrome", 0));
        sndFXAssignVolGroup2FXId(0x59, 0xA);
        sndFXAssignVolGroup2FXId(0x5A, 0xA);
        sndVolume(0x7F, 0, 0xA);
        craft->page2 = 0;
        craft->scale = 8.0f;
        for (i = 0; i < 2; i++) {
            craft->saved_ab60[i] = g_hud_craft_saved_pad_buttons[i];
            g_hud_craft_saved_pad_buttons[i] = ((u16 *)g_pad_slots)[i * 3];
        }
    }

    craft->anim_phase += dt * 0.25f * PI_F;
    if (craft->state == 1) {
        craft->fade += 2.0f * dt;
        if (craft->fade >= 1.0f) {
            craft->state = 3;
            craft->fade = 1.0f;
        }
        return;
    } else if (craft->state == 2) {
        craft->fade -= 2.0f * dt;
        if (craft->fade <= 0.0f) {
            craft->state = 0;
            g_pause_request_flags |= PAUSE_REQ_EXIT;
            heap_free(F5_PTR_GET(craft->slots, CraftMenuSlot));
            F5_PTR_SET(craft->slots, CraftMenuSlot, NULL);
            ui_text_slots_free();
            hob_inst_destroy(F5_PTR_GET(craft->model_a, void));
            F5_PTR_SET(craft->model_a, void, NULL);
            hob_inst_destroy(F5_PTR_GET(craft->model_b, void));
            F5_PTR_SET(craft->model_b, void, NULL);
            F5_PTR_SET(craft->state2, void, NULL);
            F5_PTR_SET(craft->model_count, void, NULL);
            sndFXAssignVolGroup2FXId(0x59, 0xFE);
            sndFXAssignVolGroup2FXId(0x5A, 0xFE);
            for (i = 0; i < 2; i++) {
                g_hud_craft_saved_pad_buttons[i] = craft->saved_ab60[i];
            }
        }
        if (g_pause_restores_hud_bit != 0 && (g_mission_flags & MISSION_FLAG_HUD_HIDDEN) && craft->fade < 0.0f) {
            g_mission_flags &= ~MISSION_FLAG_HUD_HIDDEN;
        }
    } else if (craft->state == 3) {
        MenuItem *table;
        MenuItem *cur;
        s32 count;

        cur = (craft->page == 0) ? k_hud_craft_menu_page_0
            : (craft->page == 1) ? k_hud_craft_menu_page_1
            : (craft->page == 2) ? k_hud_craft_menu_page_2
                                : k_hud_craft_menu_page_3;
        table = cur;

        if (craft->page == 0 && craft->save_delay != 0) {
            craft->save_delay--;
            if (craft->save_delay == 0) {
                save_options_commit();
            }
        }

        count = 0;
        for (i = 0; table[i].flags != INVALID_IDX_U16; i++) {
            if (table[i].flags & 1) {
                if (count++ == craft->sel_idx) {
                    cur = &table[i];
                }
            }
        }

            craft->pulse_t += dt;
            craft->repeat_timer -= dt;
            craft->light_ang -= dt;
            craft->anim_t += dt * 0.75f;

            if (hud_craft_menu_init(craft->ctrl, 5) != 0 && craft->page == 0) {
                if (craft->btn_held == 0) {
                    craft->btn_held = 1;
                    craft->state = 2;
                    sndFXStartEx(0x59, 0x7F, 0x40, 0);
                }
            } else if ((hud_craft_menu_init(craft->ctrl, 4) != 0 || hud_craft_menu_init(craft->ctrl, 5) != 0) && craft->page != 0 && craft->btn_held == 0) {
                craft->btn_held = 1;
                craft->page = 0;
                craft->sel_idx = 0;
                craft->page2 = 0;
                craft->scale = 8.0f;
                count = 1;
            } else {
                if (hud_craft_menu_init(craft->ctrl, 6) != 0) {
                    if (craft->btn_held == 0) {
                        craft->btn_held = 1;
                        if (cur->flags & PMENU_FLAG_SUBMENU) {
                            table = (cur->item_val == 0) ? k_hud_craft_menu_page_0
                                  : (cur->item_val == 1) ? k_hud_craft_menu_page_1
                                  : (cur->item_val == 2) ? k_hud_craft_menu_page_2
                                                         : k_hud_craft_menu_page_3;
                            count = 0;
                            for (i = 0; table[i].flags != INVALID_IDX_U16; i++) {
                                if (table[i].flags & PMENU_FLAG_SELECTABLE) {
                                    count++;
                                    if ((table[i].flags & PMENU_FLAG_SUBMENU) && table[i].item_val == craft->page) {
                                        break;
                                    }
                                }
                            }
                            craft->page = (u8)cur->item_val;
                            craft->sel_idx = count - 1;
                            craft->page2 = 0;
                            craft->scale = 8.0f;
                        } else if (cur->flags & PMENU_FLAG_EXIT_LEVEL) {
                            g_hud_craft_exit_clear_flag = 0;
                            g_hud_craft_exit_set_flag = 1;
                            level_request_exit(0);
                            craft->state = 2;
                        } else if (cur->flags & PMENU_FLAG_TOGGLE_OPT) {
                            u16 bit = cur->item_val;
                            g_game_ctx.flags[(s16)bit >> 5] ^= 1 << (bit & BITSET_WORD_MASK);
                            craft->save_delay = 3;
                        } else if (cur->flags & PMENU_FLAG_TOGGLE_MISSION) {
                            g_mission_flags ^= MISSION_FLAG_PAUSED << cur->item_val;
                            craft->save_delay = 3;
                        } else if (cur->flags & PMENU_FLAG_RESUME) {
                            craft->state = 2;
                        }
                        sndFXStartEx(0x59, 0x7F, 0x40, 0);
                    }
                } else {
                    craft->btn_held = 0;
                }
            }

            if (cur->flags & PMENU_FLAG_VOLUME_SLIDER) {
                s32 changed = 0;
                f32 v;
                if (cur->item_val == 0) {
                    v = (f32)g_game_ctx.vol[0];
                } else if (cur->item_val == 1) {
                    v = (f32)g_game_ctx.vol[1];
                } else {
                    v = (f32)g_game_ctx.vol[2];
                }
                if (hud_craft_menu_init(craft->ctrl, 2) != 0) {
                    v -= dt * 32.0f;
                    if (v < 0.0f) {
                        v = 0.0f;
                    }
                    changed = 1;
                } else if (hud_craft_menu_init(craft->ctrl, 3) != 0) {
                    v += dt * 32.0f;
                    if (v > 127.0f) {
                        v = 127.0f;
                    }
                    changed = 1;
                }
                if (changed != 0) {
                    if (cur->item_val == 0) {
                        g_game_ctx.vol[0] = (u8)(u32)v;
                    } else if (cur->item_val == 1) {
                        g_game_ctx.vol[1] = (u8)(u32)v;
                    } else {
                        g_game_ctx.vol[2] = (u8)(u32)v;
                    }
                    craft->save_delay = 3;
                    audio_options_apply();
                }
            }

            if (hud_craft_menu_init(craft->ctrl, 0) != 0 || (cur->id == PMENU_ID_SIDE_RIGHT && hud_craft_menu_init(craft->ctrl, 2) != 0)) {
                if (craft->repeat_timer <= 0.0f) {
                    craft->repeat_timer = 0.5f;
                    craft->pulse_t = 0.25f;
                    craft->sel_idx--;
                    if (craft->sel_idx < 0) {
                        craft->sel_idx = count - 1;
                    }
                    sndFXStartEx(0x5A, 0x80, 0x40, 0);
                }
            } else if (hud_craft_menu_init(craft->ctrl, 1) != 0 || (cur->id == PMENU_ID_SIDE_LEFT && hud_craft_menu_init(craft->ctrl, 3) != 0)) {
                if (craft->repeat_timer <= 0.0f) {
                    craft->repeat_timer = 0.5f;
                    craft->pulse_t = 0.25f;
                    craft->sel_idx++;
                    if (craft->sel_idx >= count) {
                        craft->sel_idx = 0;
                    }
                    sndFXStartEx(0x5A, 0x80, 0x40, 0);
                }
            } else {
                craft->repeat_timer = 0.0f;
            }

            if (g_game_ctx.flags[0] & GAME_SAVE_OPT_HUD_ENABLE) {
                g_mission_flags &= ~MISSION_FLAG_OBJ_ACTIVE;
            } else {
                g_mission_flags |= MISSION_FLAG_OBJ_ACTIVE;
            }
            player_craft_sync_option_flags(((s32 *)g_player_craft_mgr), 0);
            if (g_camera_mode != CAM_MODE_COCKPIT) {
                craft->state = 2;
            }
    }
}

static __inline__ s32 round_f32_to_s32(f32 x) {
    if (x >= 0.0f) {
        return (s32)((f64)x + 0.5);
    }
    return -(s32)(0.5 - (f64)x);
}

void hud_craft_pause_render(CraftRenderCtx *viewport, CraftPauseMenuAlt *menu) {

    u8 buf[0x80];
    VecPad40 rot_vec;
    ColorPad40 item_color;
    MatPair40 pivot_hp;
    QuatPad40 quat;
    s32 sel_count;
    s32 max_w;
    s32 line_h;
    s32 slider_w;
    s32 split_y;
    f32 pos_x;
    f32 scale_x;
    f32 scale_y;
    f32 base_h;
    MenuItem *item;
    s32 y;
    s32 i;
    s32 k;
    s32 opt_val;
    s32 wrapped;
    s32 screen_h;
    f32 margin;
    f32 mscale_y;
    f32 mscale_x;
    f32 rot_y;
    CraftTextLayer *layer;
    s32 max_col;

    scale_x = 1.0f;
    opt_val = 0;
    slider_w = 0;
    split_y = 0;
    if (g_is_low_ram_4mb != 0) {
        scale_x = 0.7f;
    }
    scale_y = 1.0f;
    if (g_is_low_ram_4mb != 0) {
        scale_y = 0.5f;
    }
    base_h = scale_y * 16.0f;

    if (g_speech_volume == 0) {
        k_hud_craft_menu_page_2[0x11].flags = (k_hud_craft_menu_page_2[0x11].flags & PMENU_FLAG_DISABLE_SEL_MASK) | PMENU_FLAG_DIMMED;
    } else {
        k_hud_craft_menu_page_2[0x11].flags = (k_hud_craft_menu_page_2[0x11].flags & PMENU_FLAG_KEEP_STYLE_MASK) | (PMENU_FLAG_DIMMED | PMENU_FLAG_SELECTABLE);
    }

    item = (menu->page == 0) ? k_hud_craft_menu_page_0 :
           (menu->page == 1) ? k_hud_craft_menu_page_1 :
           (menu->page == 2) ? k_hud_craft_menu_page_2 : k_hud_craft_menu_page_3;

    y = 0;
    max_w = 0;
    for (i = 0; i < 16; i++) {
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].flags = 0;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].flags2 = 0;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].y = 0.0f;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].scale_x = scale_x;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].scale_y = scale_y;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].color.r = F5_PTR_GET(menu->styles, CraftTextStyle)[i].color.g = F5_PTR_GET(menu->styles, CraftTextStyle)[i].color.b = F5_PTR_GET(menu->styles, CraftTextStyle)[i].color.a = 0xFF;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].color2 = 1;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].char_w = (s16)(s32)(scale_x * 8.0f);
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].char_h = (s16)(s32)(scale_y * 16.0f);
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].r = 0;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].g = 0;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].b = 0;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].a = 0xFF;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].alpha = 1;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].flags3 = -5;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].index = 0x1A;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), i, CraftTextLayer)->count = 0;
    }

    sel_count = 0;
    for (i = 0; item->flags != INVALID_IDX_U16; i++, item++) {
        u16 flags;

        line_h = (s32)(base_h + 2.0f * scale_y);
        if (slider_w == 0) {
            slider_w = (s32)(scale_x * 100.0f);
        }

        item_color.c.r = 0xE1;
        item_color.c.g = 0xAF;
        item_color.c.b = 0;
        item_color.c.a = 0xFF;
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].color = item_color.c;
        layer = F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), i, CraftTextLayer);

        if (item->flags & PMENU_FLAG_DIMMED) {
            item_color.c.r = 0xA0;
            item_color.c.g = 0x7D;
            item_color.c.b = 0;
        }
        if (item->flags & PMENU_FLAG_HEADER_WHITE) {
            item_color.c.r = 0xFF;
            item_color.c.g = 0xFF;
            item_color.c.b = 0xFF;
        }
        if (item->flags & PMENU_FLAG_SELECTABLE) {
            if (menu->sel_idx == sel_count) {
                item_color.c.r += (u8)(u32)(__sinf(2.0f * (menu->pulse_t * PI_F)) * 40.0f);
                item_color.c.g += (u8)(u32)(__sinf(2.0f * (menu->pulse_t * PI_F)) * 40.0f);
            }
            sel_count++;
        }
        F5_PTR_GET(menu->styles, CraftTextStyle)[i].color = item_color.c;

        flags = item->flags;
        if (flags & PMENU_FLAG_OBJECTIVE) {
            if (k_hud_craft_objective_names[g_current_level_id][item->id] == 0 ||
                ((((MissionObjState *)g_mission_objectives)->obj_hide_mask >> item->id) & 1)) {
                i--;
                continue;
            }
            wrapped = 0;
            max_col = 0x22;
            sprintf((char *)buf, "- %s", string_table_get(k_hud_craft_objective_names[g_current_level_id][item->id]));
            {
                s32 col;

                k = 2;
                col = 0;
                for (; buf[k] != 0; k++, col++) {
                    if (col > max_col) {
                        col = k;
                        while (col > 0) {
                            if (buf[col] == ' ') {
                                opt_val = col;
                                k += 3;
                                do {
                                    opt_val++;
                                } while (buf[opt_val] != 0);
                                while (opt_val > col) {
                                    buf[opt_val + 3] = buf[opt_val];
                                    opt_val--;
                                }
                                buf[col++] = '\n';
                                buf[col++] = ' ';
                                buf[col++] = ' ';
                                buf[col] = ' ';
                                col = k - col;
                                wrapped = 1;
                                break;
                            }
                            col--;
                        }
                    }
                }
                buf[k] = 0;
            }
            F5_PTR_GET(menu->styles, CraftTextStyle)[i].y = (f32)y;
            ui_text_layout(i, (char *)buf, 1.0f, -1);
            layer->color = item_color.c;
            if ((((MissionObjState *)g_mission_objectives)->obj_done_mask >> item->id) & 1) {
                buf[0] = '$';
                layer->color.r = 0x46;
                layer->color.g = 0xE1;
                layer->color.b = 0x46;
            }
            for (k = 0; k < layer->count; k++) {
                f32 w = (f32)(F5_PTR_GET(layer->pos, GlyphPos)[k].x + 0x10) * layer->scale_x;
                if ((f32)max_w < w) {
                    max_w = (s32)w;
                }
            }
            split_y = y + line_h;
            if (wrapped != 0) {
                s32 sy = split_y + 2;
                s32 extra = line_h + ((s8)(u8)F5_PTR_GET(menu->styles, CraftTextStyle)[i].flags3 / 2);
                s32 y2;
                split_y = sy + extra;
                y2 = y + 2;
                y = y2 + extra;
            }
        } else if (flags & PMENU_FLAG_SPACER) {
            i--;
            y += (item->id * line_h) / 2;
            continue;
        } else if (flags & PMENU_FLAG_TOGGLE_ANY) {
            char *label;
            if (flags & PMENU_FLAG_TOGGLE_OPT) {
                opt_val = (g_game_state_flags[item->item_val >> 5] & (1 << (item->item_val & BITSET_WORD_MASK))) != 0;
            } else if (flags & PMENU_FLAG_TOGGLE_MISSION) {
                opt_val = g_mission_flags & (1 << item->item_val);
            } else {
                opt_val = 1;
            }
            if (item->flags & PMENU_FLAG_INVERT_OPT) {
                opt_val = !opt_val;
            }
            sprintf((char *)buf, "%s  A", string_table_get(item->id));
            ui_text_layout(i, (char *)buf, 1.0f, -1);
            if (max_w < F5_PTR_GET(layer->pos, GlyphPos)[layer->count - 1].x + 0x20) {
                max_w = F5_PTR_GET(layer->pos, GlyphPos)[layer->count - 1].x + 0x20;
            }
            label = string_table_get(item->id);
            sprintf((char *)buf, "%s\n%sAAA", label, string_table_get(opt_val ? 0x43 : 0x44));
            F5_PTR_GET(menu->styles, CraftTextStyle)[i].y = (f32)y;
            ui_text_layout(i, (char *)buf, 1.0f, -1);
            layer->count -= 2;
        } else if (flags & PMENU_FLAG_SLIDER_LABEL) {
            char *label_left = string_table_get(0x4F);
            sprintf((char *)buf, "%sAA\nA%sAA", label_left, string_table_get(0x50));
            F5_PTR_GET(menu->styles, CraftTextStyle)[i].y = (f32)y;
            ui_text_layout(i, (char *)buf, 1.0f, -1);
            y -= line_h;
            layer->count -= 2;
        } else if (flags & PMENU_FLAG_SLIDER_BAR) {
            F5_PTR_GET(menu->styles, CraftTextStyle)[i].y = (f32)y;
            F5_PTR_GET(menu->styles, CraftTextStyle)[i].color2 = 0;
            sprintf((char *)buf, "O");
            ui_text_layout(i, (char *)buf, 1.0f, -1);
            F5_PTR_GET(layer->chars, u16)[0] = menu->flags;
            layer->y += (base_h - layer->scale_y * 10.0f) * 0.5f;
            if (item->item_val == 0) {
                f32 sx;
                if (item->id == 0) {
                    opt_val = ((SaveVols *)&g_game_ctx)->vol0;
                } else if (item->id == 1) {
                    opt_val = ((SaveVols *)&g_game_ctx)->vol1;
                } else {
                    opt_val = ((SaveVols *)&g_game_ctx)->vol2;
                }
                sx = (((f32)slider_w * 0.0625f) / 127.0f) * (f32)opt_val;
                layer->color.a = 0xFF;
                layer->scale_x = sx;
                if (sx < 0.01f) {
                    layer->color.a = 0;
                    layer->scale_x = 1.0f;
                }
                layer->x = (f32)(-slider_w / 2);
                layer->flags |= 1;
                layer->scale_y *= 0.8f;
            } else {
                f32 sx;
                if (g_is_low_ram_4mb != 0) {
                    layer->y += base_h * 0.5f;
                } else {
                    layer->y += 2.0f * layer->scale_y;
                }
                layer->color.b = 0;
                layer->color.g = 0;
                layer->color.r = 0;
                y -= line_h;
                layer->color.a = 0x7F;
                sx = ((f32)slider_w + 2.0f) * 0.0625f;
                layer->x = (f32)(-(slider_w + 2) / 2);
                layer->scale_y = 1.0f;
                layer->flags |= 1;
                layer->scale_x = sx;
            }
        } else {
            sprintf((char *)buf, "%sA\nA", string_table_get(item->id));
            ui_text_layout(i, (char *)buf, 1.0f, -1);
            layer->count -= 2;
            if (item->id == PMENU_ID_SIDE_LEFT) {
                layer->x = (f32)(-(screen_get_width() * 0x32) / 320);
            } else if (item->id == PMENU_ID_SIDE_RIGHT) {
                layer->x = (f32)((screen_get_width() * 0x32) / 320 - F5_PTR_GET(layer->pos, GlyphPos)[layer->count].x);
            } else {
                layer->x = -((f32)F5_PTR_GET(layer->pos, GlyphPos)[layer->count].x * layer->scale_x) * 0.5f;
            }
            layer->y = (f32)y;
        }
        y += line_h;
    }

    screen_h = F5_PTR_GET(viewport->screen, ScreenInfo)->screen_h;
    margin = (f32)screen_h / 4.1f;
    if (menu->page == 0) {
        if (split_y == 0) {
            split_y = (s32)menu->scale;
        }
    }
    if (split_y > 0) {
        opt_val = (s32)-((f32)(screen_h / 2) - margin);
        y -= split_y;
    } else {
        f32 max_y = (f32)screen_h - 2.0f * margin;
        if (max_y < (f32)y) {
            y = (s32)max_y;
        }
    }

    item = (menu->page == 0) ? k_hud_craft_menu_page_0 :
           (menu->page == 1) ? k_hud_craft_menu_page_1 :
           (menu->page == 2) ? k_hud_craft_menu_page_2 : k_hud_craft_menu_page_3;

    for (i = 0; item->flags != INVALID_IDX_U16; item++, i++) {
        layer = F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), i, CraftTextLayer);

        if (item->flags & PMENU_FLAG_SPACER) {
            i--;
            continue;
        }
        if (item->flags & PMENU_FLAG_OBJECTIVE) {
            if (k_hud_craft_objective_names[g_current_level_id][item->id] == 0 ||
                ((((MissionObjState *)g_mission_objectives)->obj_hide_mask >> item->id) & 1)) {
                i--;
                continue;
            }
            layer->x = (f32)(-max_w / 2);
        } else if (item->flags & PMENU_FLAG_TOGGLE_ANY) {
            layer->count--;
            k = layer->count;
            if (k >= 0) {
                while (--k >= 0 && F5_PTR_GET(layer->pos, GlyphPos)[layer->count].y <= F5_PTR_GET(layer->pos, GlyphPos)[k].y) {
                }
            }
            for (k++; k < layer->count; k++) {
                F5_PTR_GET(layer->pos, GlyphPos)[k].x = max_w - (F5_PTR_GET(layer->pos, GlyphPos)[layer->count].x - F5_PTR_GET(layer->pos, GlyphPos)[k].x);
                F5_PTR_GET(layer->pos, GlyphPos)[k].y = F5_PTR_GET(layer->pos, GlyphPos)[0].y;
            }
            layer->x = (f32)(-max_w / 2) * layer->scale_x;
        } else if (item->flags & PMENU_FLAG_SLIDER_LABEL) {
            u16 *chars = F5_PTR_GET(layer->chars, u16);
            k = 0;
            if (k < layer->count) {
                do {
                    k++;
                } while (k < layer->count && F5_PTR_GET(layer->pos, GlyphPos)[0].y >= F5_PTR_GET(layer->pos, GlyphPos)[k].y);
            }
            chars[k] = INVALID_IDX_U16;
            chars[k - 1] = INVALID_IDX_U16;
            chars[k - 2] = INVALID_IDX_U16;
            layer->x = (f32)(-slider_w / 2) - (f32)F5_PTR_GET(layer->pos, GlyphPos)[k - 1].x * layer->scale_x;
            opt_val = F5_PTR_GET(layer->pos, GlyphPos)[k - 1].x + slider_w;
            if (g_is_low_ram_4mb != 0) {
                opt_val = (s32)((f32)opt_val * 1.3f);
            }
            for (; k < layer->count; k++) {
                F5_PTR_GET(layer->pos, GlyphPos)[k].x += opt_val;
                F5_PTR_GET(layer->pos, GlyphPos)[k].y = F5_PTR_GET(layer->pos, GlyphPos)[0].y;
            }
        }

        if (split_y > 0) {
            if (layer->y < (f32)split_y) {
                layer->y += (f32)opt_val;
            } else {
                f32 factor;
                layer->y -= (f32)split_y;
                factor = 0.75f;
                if (g_is_indoor_sector_level == 0) {
                    factor = 0.78f;
                }
                layer->y += ((f32)(screen_h / 2) - margin * factor) - (f32)y;
            }
        } else {
            layer->y += (f32)(-y / 2);
        }
        layer->x = (f32)round_f32_to_s32(layer->x);
    }

    if (i > 0 && menu->state == 3) {
        DrawNode *head;
        DrawNode *tail;

        F5_PTR_SET(F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 0, CraftTextLayer)->next, struct CraftTextLayer, NULL);
        head = (DrawNode *)ui_text_slots_build_list();
        tail = head;
        while (F5_PTR_GET(tail->next, struct DrawNode) != NULL) {
            tail = F5_PTR_GET(tail->next, struct DrawNode);
        }
        F5_PTR_SET(tail->next, struct DrawNode, F5_PTR_GET(F5_PTR_GET(viewport->screen, ScreenInfo)->list, DrawNode));
        F5_PTR_SET(F5_PTR_GET(viewport->screen, ScreenInfo)->list, DrawNode, head);
    }

    mscale_y = 0.032136f;
    if (g_is_indoor_sector_level != 0) {
        mscale_y = 0.055675615f;
        pos_x = 0.030000001f;
    }
    mscale_x = mscale_y * 1.1f;
    if (g_is_indoor_sector_level == 0) {
        mscale_x *= 1.02f;
        pos_x = 0.02f;
    }
    pos_x += (__cosf(menu->anim_t * PI_F) + 1.0f) * 0.5f * (-1.0f - pos_x);
    rot_y = (__cosf(menu->anim_t * PI_F) + 1.0f) * 0.5f * 180.0f;

    if (mscale_y > 0.0005f) {
        s32 n;
        CraftModelPart *part;

        g_hud_craft_light.dir.x = __sinf(menu->light_ang);
        g_hud_craft_light.dir.y = __cosf(menu->light_ang);
        g_hud_craft_light.dir.z = 0.0f;
        vec3_normalize(&g_hud_craft_light.dir);

        {
            CraftModelInst *m0;
            f32 scale0;
            void *mat0;
            if (rot_y > 90.0f) {
                if (menu != NULL) {
                    m0 = F5_PTR_GET(menu->model0, CraftModelInst);
                }
            }
            m0 = F5_PTR_GET(menu->model0, CraftModelInst);
            rot_vec.v.x = 0.0f;
            rot_vec.v.y = rot_y;
            rot_vec.v.z = 0.0f;
            scale0 = F5_PTR_GET(m0->def, ModelDef)->scale;
            mat0 = &m0->u.m.mat;
            matrix_scale_init(mat0, mscale_x * scale0 * 0.01f, mscale_y * scale0 * 0.01f, mscale_y * scale0 * 0.01f);
            if (hob_inst_get_hardpoint(F5_PTR_GET(menu->model0, CraftModelInst), "p", 0, &pivot_hp, 0, 0) == 0) {
                matrix_scatter_copy_orthonormalize(&pivot_hp, mat0);
            }
            vec3_add_inplace(mat0, pivot_hp.pos.x, pivot_hp.pos.y, pivot_hp.pos.z);
            drive_trig_pair_step(&quat, &pivot_hp.axis, rot_y);
            quat_to_matrix_convert_b(mat0, &quat);
            vec3_add_inplace(mat0, -pivot_hp.pos.x, -pivot_hp.pos.y, -pivot_hp.pos.z);
            sincos_rotate_buffer_scaled(mat0, 90.0f);
            vec3_add_inplace(mat0, pos_x, 0.0f, 1.0f);
        }

        {
            CraftModelInst *m1 = F5_PTR_GET(menu->model1, CraftModelInst);
            f32 scale1 = F5_PTR_GET(m1->def, ModelDef)->scale;
            void *mat1 = &m1->u.m.mat;
            matrix_scale_init(mat1, mscale_x * scale1 * 0.01f, mscale_y * scale1 * 0.01f, mscale_y * scale1 * 0.01f);
            vec3_add_inplace(mat1, pivot_hp.pos.x, pivot_hp.pos.y, pivot_hp.pos.z);
            quat_to_matrix_convert_b(mat1, &quat);
            vec3_add_inplace(mat1, -pivot_hp.pos.x, -pivot_hp.pos.y, -pivot_hp.pos.z);
            sincos_rotate_buffer_scaled(mat1, 90.0f);
            vec3_add_inplace(mat1, pos_x, 0.0f, 1.0f);
        }

        hob_inst_enqueue_draw(viewport, F5_PTR_GET(menu->model0, CraftModelInst), 1, 5);
        hob_inst_enqueue_draw(viewport, F5_PTR_GET(menu->model1, CraftModelInst), 1, 5);

        n = *F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(menu->model0, CraftModelInst)->def, ModelDef)->part_count, u16);
        part = F5_PTR_GET(menu->model0, CraftModelInst)->u.parts;
        while (n > 0) {
            CraftMeshNode *node = F5_PTR_GET(part->head, CraftMeshNode);
            n--;
            part++;
            while (node != NULL) {
                node->flags = 0x800;
                F5_PTR_SET(node->model, void, &g_hud_craft_light);
                node = F5_PTR_GET(node->next, struct CraftMeshNode);
            }
        }

        n = *F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(menu->model1, CraftModelInst)->def, ModelDef)->part_count, u16);
        part = F5_PTR_GET(menu->model1, CraftModelInst)->u.parts;
        while (n > 0) {
            CraftMeshNode *node = F5_PTR_GET(part->head, CraftMeshNode);
            n--;
            part++;
            while (node != NULL) {
                node->flags = 0x800;
                F5_PTR_SET(node->model, void, &g_hud_craft_light);
                node = F5_PTR_GET(node->next, struct CraftMeshNode);
            }
        }

        if (F5_PTR_GET(menu->model2, CraftMeshNodeRef) != NULL) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(menu->model2, CraftMeshNodeRef)->node, CraftMeshNode)->model, void, &g_hud_craft_light);
            g_hud_craft_light_anim_t += viewport->dt;
            rot_vec.v.x = __sinf(g_hud_craft_light_anim_t * 0.8f) * 0.0625f;
            rot_vec.v.y = __cosf(g_hud_craft_light_anim_t * 0.8f) * 0.0625f;
            rot_vec.v.z = __sinf(g_hud_craft_light_anim_t * 1.1f) * 0.0625f;
            logo_float_table_fill(&rot_vec.v, 1.0f);
        }
    }
}

static __inline__ CraftObj *hud_craft_player_obj(CraftGlobalPlayer *g, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->objs[idx], CraftObj);
}

static __inline__ CraftObj *get_player_objs(F5_PTR_CELL(CraftObj) *objs, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(objs[idx], CraftObj);
}

static __inline__ s32 hud_craft_flag_bit(s32 x, s32 b) {
    return (x >> b) & 1;
}

f32 hud_craft_player_bit(u32 player_idx) {

    f32 max_val;
    F5_PTR_CELL(CraftObj) *objs;

    if (F5_PTR_GET(hud_craft_player_obj(((CraftGlobalPlayer *)g_player_craft_mgr), player_idx)->sub, CraftSub)->scale <= 0.0f) {
        return 0.0f;
    }
    max_val = F5_PTR_GET(((CraftGlobalPlayer *)g_player_craft_mgr)->objs[0], CraftObj)->scale;
    objs = ((CraftGlobalPlayer *)g_player_craft_mgr)->objs;
    if (hud_craft_flag_bit(((CraftGlobalPlayer *)g_player_craft_mgr)->flags, 1)) {
        max_val /= 1.1f;
    }
    return F5_PTR_GET(get_player_objs(objs, player_idx)->sub, CraftSub)->scale / max_val;
}

s32 hud_craft_name_walk(void *dst_name, void *src_name) {

    if (src_name == NULL) {
        return 0;
    }
    name_table_entry_walk(dst_name, src_name);
    return 0;
}

void hud_craft_layer_update_a(BfLayerRec *layer, f32 scale) {
    layer->scale_x = layer->scale_y = scale;
    layer->pos_x *= scale;
    layer->pos_y *= scale;
}

void hud_craft_layer_update_b(BfLayerRec *src_layer, BfLayerRec *shadow_layer) {
    *shadow_layer = *src_layer;
    F5_PTR_SET(src_layer->next, struct BfLayerRec, shadow_layer);
    shadow_layer->color.r = shadow_layer->color.g = shadow_layer->color.b = 0;
    shadow_layer->pos_x += 1.0f;
    shadow_layer->pos_y += 1.0f;
}

void hud_craft_actor_create(void) {

    s32 i;
    s32 count = 0;

    for (i = 0; i < 4; i++) {
        if (k_hud_craft_objective_names[g_current_level_id][i] != 0) {
            count++;
        }
    }

    ((CraftStruct *)g_mission_objectives)->flags = count;
    g_hud_craft_actor_id = actor_create(hud_craft_actor_handler, 0, 4, 0x64);
    hud_craft_actor_message();
}

void hud_craft_actor_message(void) {

    actor_send_msg(((s32)g_hud_craft_actor_id), ACTOR_MSG_HUD_RESET, 0);
    hud_craft_radar_clear();
}

void hud_craft_color_set(F5ColorRGBA *color, f32 fade_speed) {

    (*(F5ColorRGBA *)g_hud_craft_fade_color) = *color;
    actor_send_msg(F5_PTR(void, g_hud_craft_actor_id), ACTOR_MSG_DAMAGE, &fade_speed);
}

void hud_craft_minimap_init(CraftMinimap *mm, s32 col) {
    extern u8 k_hud_craft_nibble_lut[];

    s32 y;
    s32 y_end;
    s32 fx1;
    s32 fx2;
    s32 fy;
    s32 dfy;
    u8 *hmap;
    u8 (*dst_rows)[32];

    if (g_has_heightmap_terrain == 0) {
        return;
    }

    fx1 = (s32)((col * mm->scale_x + mm->off_x) * 256.0f);
    fx2 = fx1 + (s32)(mm->scale_x * 256.0f);
    fy = (s32)(((mm->center_y - 0x20) * mm->scale_y + mm->off_y) * 256.0f);
    y = mm->center_y - 0x20;
    dfy = (s32)(mm->scale_y * 256.0f);
    hmap = F5_PTR_GET(F5_PTR(CraftTerrain, g_terrain_state)->heightmap, u8);
    dst_rows = (u8 (*)[32])&mm->map[0][(col >> 1) & RADAR_COL_BYTE_MASK];
    y_end = mm->center_y + RADAR_HALF_SPAN;

    if (y >= y_end) {
        return;
    }
    do {
        u8 *row;
        u8 *sample_left;
        u16 packed;

        if (fy >= 0) {
            s32 iy = fy >> 8;
            if (iy >= g_hud_craft_radar_map_height) {
                row = hmap + (g_hud_craft_radar_map_height - 1) * g_hud_craft_radar_map_stride;
            } else {
                row = hmap + iy * g_hud_craft_radar_map_stride;
            }
        } else {
            row = hmap;
        }

        if (fx1 >= 0) {
            s32 ix = fx1 >> 8;
            if (ix < g_hud_craft_radar_map_stride) {
                sample_left = row + ix;
            } else {
                u8 *t = row - 1;
                sample_left = t + g_hud_craft_radar_map_stride;
            }
        } else {
            sample_left = row;
        }

        if (fx2 >= 0) {
            s32 ix = fx2 >> 8;
            if (ix < g_hud_craft_radar_map_stride) {
                row = row + ix;
            } else {
                u8 *t = row - 1;
                row = t + g_hud_craft_radar_map_stride;
            }
        }

        fy += dfy;
        packed = ((((s8)*sample_left + RADAR_HMAP_BIAS) << 8) & RADAR_PACKED_HI_MASK) | (((s8)*row + RADAR_HMAP_BIAS) & RADAR_PACKED_LO_MASK);
        dst_rows[y & RADAR_ROW_MASK][0] = (k_hud_craft_nibble_lut[packed >> 12] << 4) | k_hud_craft_nibble_lut[(packed >> 4) & RADAR_NIBBLE_LO_MASK];
        y++;
    } while (y < y_end);
}

void hud_craft_minimap_update(CraftMinimapAlt *mm, s32 col) {
    s32 x1;
    s32 x2;
    s32 cx1;
    s32 cx2;
    s32 y;
    s32 y_end;
    s32 fy;
    s32 dfy;
    u8 mask1;
    u8 mask2;
    u8 *dst;

    x1 = (s32)(((col * mm->scale_x + mm->off_x) * 256.0f + 512.0f) * FX_INV_256);
    x2 = (s32)((((col + 1) * mm->scale_x + mm->off_x) * 256.0f + 512.0f) * FX_INV_256);

    cx1 = 0;
    if (x1 >= 0) {
        cx1 = (x1 < mm->w) ? x1 : (mm->w - 1);
    }
    cx2 = 0;
    if (x2 >= 0) {
        cx2 = (x2 < mm->w) ? x2 : (mm->w - 1);
    }

    fy = (s32)(((mm->center_y - 0x20) * mm->scale_y + mm->off_y) * 256.0f) + 0x80;
    x2 = cx2;
    x1 = cx1 >> 3;
    mask1 = RADAR_BIT_MSB >> (cx1 & 7);
    mask2 = RADAR_BIT_MSB >> (x2 & 7);
    x2 >>= 3;
    y = mm->center_y - RADAR_HALF_SPAN;
    dfy = (s32)(mm->scale_y * 256.0f);
    dst = &mm->map[0][(col >> 1) & RADAR_COL_BYTE_MASK];
    y_end = mm->center_y + RADAR_HALF_SPAN;

    for (; y < y_end; y++) {
        s32 iy = fy >> 8;
        u8 *bits = F5_PTR_GET(mm->bits, u8);
        u8 *row;
        u8 *out;
        u8 px;
        u8 out_px;

        if (iy >= 0) {
            u32 stride = mm->w >> 3;
            if (iy < mm->h) {
                row = bits + iy * stride;
            } else {
                row = bits + (mm->h - 1) * stride;
            }
        } else {
            row = bits;
        }

        out = (u8 *)(((y & RADAR_ROW_MASK) << 5) + (unsigned long)dst);
        px = 0;
        if (row[x1] & mask1) {
            px = RADAR_WALL_PX_HI;
        }
        out_px = px;
        if (row[x2] & mask2) {
            out_px |= RADAR_WALL_PX_LO;
        }
        *out = out_px;
        fy += dfy;
    }
}

static inline u16 sample_packed(u8 *hmap, s32 x0, s32 x1, s32 y) {
    u8 *row;
    u8 *sample_left;

    if (y >= 0) {
        if ((y >> 8) >= g_hud_craft_radar_map_height) {
            row = hmap + (g_hud_craft_radar_map_height - 1) * g_hud_craft_radar_map_stride;
        } else {
            row = hmap + (y >> 8) * g_hud_craft_radar_map_stride;
        }
    } else {
        row = hmap;
    }

    if (x0 >= 0) {
        s32 tx = x0 >> 8;
        if (tx < g_hud_craft_radar_map_stride) {
            sample_left = row + tx;
        } else {
            u8 *t = row - 1;
            sample_left = t + g_hud_craft_radar_map_stride;
        }
    } else {
        sample_left = row;
    }

    if (x1 >= 0) {
        s32 tx = x1 >> 8;
        if (tx < g_hud_craft_radar_map_stride) {
            row = row + tx;
        } else {
            u8 *t = row - 1;
            row = t + g_hud_craft_radar_map_stride;
        }
    }

    return (u16)(((((s8)*sample_left + RADAR_HMAP_BIAS) << 8) & RADAR_PACKED_HI_MASK) | (((s8)*row + RADAR_HMAP_BIAS) & RADAR_PACKED_LO_MASK));
}

void hud_craft_radar_init(CraftRadar *radar, s32 row_z) {
    extern u8 k_hud_craft_nibble_lut[16];

    f32 sx;
    s32 x_start;
    f32 sy;
    s32 x0;
    s32 y0;
    s32 y1;
    s32 dx;
    s32 i;
    s32 end;
    u8 *dst;
    u8 *hmap;

    if (g_has_heightmap_terrain == 0) {
        return;
    }

    sx = radar->scale_x;
    x_start = radar->center_x - 32;
    sy = radar->scale_y;
    x0 = (s32)((((f32)x_start * sx) + radar->off_x) * 256.0f);
    y0 = (s32)((((f32)row_z * sy) + radar->off_y) * 256.0f);
    y1 = y0 + (s32)(sy * 256.0f);
    dx = (s32)(sx * 256.0f);
    i = x_start / 2;
    hmap = F5_PTR_GET(F5_PTR(CraftLevel, g_terrain_state)->hmap, u8);
    dst = radar->tex + ((row_z & RADAR_ROW_MASK) << 5);
    end = i + 32;

    for (; i < end; i++) {
        u16 packed;

        packed = sample_packed(hmap, x0, x0 + dx, y0);
        dst[i & RADAR_COL_BYTE_MASK] = (k_hud_craft_nibble_lut[packed >> 12] << 4) | k_hud_craft_nibble_lut[(packed >> 4) & RADAR_NIBBLE_LO_MASK];

        packed = sample_packed(hmap, x0, x0 + dx, y1);
        x0 += dx * 2;
        dst[(i & RADAR_COL_BYTE_MASK) + RADAR_ROW_STRIDE] = (k_hud_craft_nibble_lut[packed >> 12] << 4) | k_hud_craft_nibble_lut[(packed >> 4) & RADAR_NIBBLE_LO_MASK];
    }
}

void hud_craft_radar_update(CraftRadarAlt *radar, s32 row_z) {
    f32 sx = radar->scale_x;
    f32 fx0;
    f32 sx256;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 step;
    u8 *row0;
    u8 *row1;
    u8 *dst;
    s32 i;
    s32 end;

    fx0 = (((f32)(radar->center_x - 32) * sx) + radar->off_x) * 256.0f + 512.0f;
    sx256 = sx * 256.0f;
    y0 = (s32)((((f32)row_z * radar->scale_y) + radar->off_y) * 256.0f) + RADAR_HMAP_BIAS;
    x0 = (s32)fx0;
    x1 = x0 + (s32)sx256;
    step = (s32)(2.0f * sx256);

    if (y0 < 0) {
        row0 = F5_PTR_GET(radar->bitmap, u8);
    } else if ((y0 >> 8) >= radar->height) {
        row0 = F5_PTR_GET(radar->bitmap, u8) + (radar->height - 1) * (radar->width >> 3);
    } else {
        row0 = F5_PTR_GET(radar->bitmap, u8) + (y0 >> 8) * (radar->width >> 3);
    }

    y0 += (s32)(radar->scale_y * 256.0f);
    if (y0 < 0) {
        row1 = F5_PTR_GET(radar->bitmap, u8);
    } else if ((y0 >> 8) >= radar->height) {
        row1 = F5_PTR_GET(radar->bitmap, u8) + (radar->height - 1) * (radar->width >> 3);
    } else {
        row1 = F5_PTR_GET(radar->bitmap, u8) + (y0 >> 8) * (radar->width >> 3);
    }

    i = (radar->center_x - 32) / 2;
    dst = radar->tex + ((row_z & RADAR_ROW_MASK) << 5);
    end = i + 32;
    for (; i < end; i++) {
        u8 px_row0;
        u8 px_row1;
        if (x0 > 0 && (x0 >> 8) < radar->width) {
            px_row0 = (row0[x0 >> 11] & (RADAR_BIT_MSB >> ((x0 >> 8) & 7))) ? RADAR_WALL_PX_HI : 0;
            px_row1 = (row1[x0 >> 11] & (RADAR_BIT_MSB >> ((x0 >> 8) & 7))) ? RADAR_WALL_PX_HI : 0;
        } else {
            px_row1 = 0;
            px_row0 = 0;
        }
        if (x1 > 0 && (x1 >> 8) < radar->width) {
            if (row0[x1 >> 11] & (RADAR_BIT_MSB >> ((x1 >> 8) & 7))) {
                px_row0 |= RADAR_WALL_PX_LO;
            }
            if (row1[x1 >> 11] & (RADAR_BIT_MSB >> ((x1 >> 8) & 7))) {
                px_row1 |= RADAR_WALL_PX_LO;
            }
        }
        x0 += step;
        x1 += step;
        dst[i & RADAR_COL_BYTE_MASK] = px_row0;
        dst[(i & RADAR_COL_BYTE_MASK) + RADAR_ROW_STRIDE] = px_row1;
    }
}

#define W10(x) do { do { do { do { do { do { do { do { do { do { x; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0)
#define W80(x) W10(W10(W10(W10(W10(W10(W10(W10(x))))))))
CraftRadarObj *hud_craft_radar_assets_init(F5_PTR_CELL(void) *out_node, F5_PTR_CELL(void) *out_mtx) {

    u8 pad_sp[0x140];
    u8 rowbuf[0x100];
    s32 i;
    CraftRadarObj *r;
    u32 stride;
    u32 half_h;
    u8 *hdr;
    CraftRadarTri *tri;
    u16 tex_id;
    f32 ang;

    (void)pad_sp;
    r = heap_alloc(sizeof(CraftRadarObj), 0);
    F5_PTR_SET(g_hud_craft_radar_obj, void, (void *)(r));
    mem_zero_dcache(r, sizeof(CraftRadarObj));
    if (g_is_indoor_sector_level != 0) {
        r->scale_c = 0.33333334f;
        r->scale_b = 0.33333334f;
        r->scale_d = 0.768f;
        r->scale_e = 0.768f;
        r->scale_f = F5_PTR_GET(F5_PTR_GET(g_world_sector, CraftWorldSector)->origin, CraftWorldOrigin)->scale_x * -10.0f;
        r->scale_g = F5_PTR_GET(F5_PTR_GET(g_world_sector, CraftWorldSector)->origin, CraftWorldOrigin)->scale_y * -10.0f;
        g_hud_craft_radar_map_height = 0;
        g_hud_craft_radar_map_stride = 0;
        for (i = 0; i < RADAR_TEX_SIZE; i++) {
            r->tex[i] = 0;
        }
        sprintf((char *)rowbuf, "level/m%02d/map", g_current_level_id);
        hdr = asset_load_file((char *)rowbuf, 0);
        F5_PTR_SET(r->bits_a, u8, hdr);
        i = (hdr[0x13] << 8) | hdr[0x12];
        r->map_width = i;
        i = (hdr[0x17] << 8) | hdr[0x16];
        r->map_height = i;
        i = (hdr[0xB] << 8) | hdr[0xA];
        F5_PTR_SET(r->bits_b, u8, hdr + i);
        half_h = (u32)r->map_height >> 1;
        r->scale_f = (((f32)r->map_width * -0.5f * 1000.0f * FX_INV_256) - (F5_PTR_GET(F5_PTR_GET(g_world_sector, CraftWorldSector)->origin, CraftWorldOrigin)->scale_x * 10.0f)) * -0.256f;
        r->map_width = (r->map_width + 0x1F) & -0x20;
        stride = (u32)r->map_width >> 3;
        r->scale_g = (((f32)r->map_height * -0.5f * 1000.0f * FX_INV_256) - (F5_PTR_GET(F5_PTR_GET(g_world_sector, CraftWorldSector)->origin, CraftWorldOrigin)->scale_y * 10.0f)) * -0.256f;
        for (i = 0; (u32)i < half_h; i++) {
            c_memcpy(rowbuf, F5_PTR_GET(r->bits_b, u8) + i * stride, stride);
            c_memcpy(F5_PTR_GET(r->bits_b, u8) + i * stride, F5_PTR_GET(r->bits_b, u8) + (r->map_height - i - 1) * stride, stride);
            c_memcpy(F5_PTR_GET(r->bits_b, u8) + (r->map_height - i - 1) * stride, rowbuf, stride);
        }
        g_hud_craft_radar_distance_near = 20.0f;
        g_hud_craft_radar_distance_far = 70.0f;
    } else {
        if (g_has_heightmap_terrain == 0) {
            r->scale_b = r->scale_c = 0.025f;
        } else {
            r->scale_b = r->scale_c = 0.05f;
        }
        r->scale_d = (1.0f / r->scale_b) * (1.0f / (F5_PTR(CraftMapInfo, g_terrain_state)->off_x * 4.0f));
        r->scale_e = (1.0f / r->scale_c) * (1.0f / (F5_PTR(CraftMapInfo, g_terrain_state)->off_y * 4.0f));
        r->scale_f = F5_PTR(CraftMapInfo, g_terrain_state)->scale_x * (1.0f / (F5_PTR(CraftMapInfo, g_terrain_state)->off_x * 4.0f));
        r->scale_g = F5_PTR(CraftMapInfo, g_terrain_state)->scale_y * (1.0f / (F5_PTR(CraftMapInfo, g_terrain_state)->off_y * 4.0f));
        g_hud_craft_radar_map_stride = F5_PTR(CraftMapInfo, g_terrain_state)->w + 1;
        g_hud_craft_radar_map_height = F5_PTR(CraftMapInfo, g_terrain_state)->h + 1;
        g_hud_craft_radar_distance_near = 50.0f;
        g_hud_craft_radar_distance_far = 150.0f;
    }
    if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        g_hud_craft_radar_distance_far *= 2.0f;
    }
    i = 0;
    r->header_flags = 1;
    strcpy(r->name, "radar_disp");
    F5_PTR_SET(r->model, void, &k_hud_craft_radar_model);
    r->flags = (s32)r;
    r->z = 1;
    r->y = 0x40;
    r->x = 0x40;
    r->render_state = 0x03000000;
    F5_PTR_SET(r->name_ptr, char, r->name);
    r->alpha = tex_desc_relay(&r->header_flags, &r->flags);
    F5_PTR_SET(r->tex_ptr, void, F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, CraftInstRec)[F5_PTR_GET(texmat_table, CraftTexMat)[r->alpha].slot].pixels, void));
    r->flags2 = tex_load_single("ov/ov_rdir", 0, 0);
    r->scale_z = 0;
    r->scale_y = 0;
    r->scale_x = 0;
    F5_PTR_SET(r->model_a, void, &r->model_b);
    F5_PTR_SET(r->model_b, void, &r->render_state2);
    r->render_state2 = 0;
    r->render_state3 = 0;
    r->render_state5 = 0;
    r->render_state6 = 0;
    r->render_state4 = 0x02770000;
    F5_PTR_SET(r->model_c, void, &r->flags3);
    F5_PTR_SET(r->model_d, void, r->vtx);
    r->emitter = 0;
    node_pending_pair_clear(&r->render_state2);
    r->flags4 = 0;
    r->flags3 = 0;
    F5_PTR_SET(r->model_e, void, r->tris);
    r->state = 8;
    for (tri = r->tris; i < 16; i++, tri++) {
        tri->flags2 = 0x090C8005;
        tri->tex_addr = 0;
        tri->flags = 0x86;
        tri->vtx0 = 0xA;
        tri->vtx1 = i % 8;
        tri->vtx2 = (i + 1) % 8;
        tri->uv_u0 = 0x800;
        tri->uv_v0 = 0x1000;
        tri->uv_u1 = 0;
        tri->uv_v1 = 0;
        tri->uv_u2 = 0x1000;
        tri->uv_v2 = 0;
        if (i >= 8) {
            tex_id = r->alpha;
            tri->r = 0xFF;
            tri->g = 0xFF;
            tri->b = 0xFF;
            tri->a = 0xD2;
        } else {
            tex_id = r->flags2;
            tri->r = 0xFF;
            tri->g = 0x8F;
            tri->b = 0x20;
            tri->a = 0xFF;
        }
        tri->tex_addr = F5_PACK_MAT_ONLY(tex_id);
    }
    for (i = 0; i < 8; i++) {
        f32 fi;
        W80(fi = (f32)i);
        ang = (2.0f * (fi * PI_F) * 0.125f) - 0.3926991f;
        r->vtx[i].x = (s16)(s32)(sinf(ang) * 256.0f);
        r->vtx[i].y = (s16)(s32)(-__cosf(ang) * 256.0f);
        r->vtx[i].z = 0;
    }
    r->index_a = 0;
    r->index_b = 0;
    r->index_c = 0;
    r->flags5 = 0;
    F5_PTR_SET(*out_node, void, &r->scale_x);
    F5_PTR_SET(*out_mtx, void, r->mtx854);
    if (g_is_indoor_sector_level != 0) {
        matrix_scale_init(r->mtx854, 0.212f, 0.212f, 0.212f);
        vec3_add_inplace(r->mtx854, 0.885f, -0.54f, 1.2f);
    } else {
        matrix_scale_init(r->mtx854, 0.112f, 0.112f, 0.112f);
        vec3_add_inplace(r->mtx854, 0.475f, -0.295f, 1.2f);
    }
    r->count = 0;
    r->index_d = -1;
    r->scale_a = 2.0f;
    g_hud_craft_radar_blink_enable = 0;
    g_hud_craft_radar_blink_phase = 0;
    g_hud_craft_radar_blink_t = 0.0f;
    {
        s32 dt = (s32)r;
        dt = (dt ^ (s32)out_node) + 3;
        dt = (dt ^ (s32)out_mtx) + 8;
        dt ^= (s32)r;
        (void)dt;
    }
    return r;
}

void hud_craft_radar_rotate(CraftRadarRotate *radar, CraftVec3f *player_pos, f32 fwd_x, f32 fwd_z, f32 fade_alpha) {
    CraftSlice *slice = radar->slices;
    u16 cx;
    u16 cz;
    u16 px;
    u16 pz;
    f32 angle;
    f32 s;
    f32 c;
    s32 i;

    cx = (s32)float_fmod_wrap(player_pos->x * radar->inv_scale_x * 64.0f, 4096.0f) + 0x1000;
    cz = (s32)float_fmod_wrap(player_pos->z * radar->inv_scale_z * 64.0f, 4096.0f) + 0x1000;

    s = fsin(-0.3926990926f);
    c = fcos(-0.3926990926f);
    px = cx + (s32)((s * fwd_z + c * fwd_x) * 0.45f * 4096.0f);
    pz = cz - (s32)(-(c * fwd_z - s * fwd_x) * 0.45f * 4096.0f);

    for (i = 0; i < 8; i++) {
        s32 nx;
        s32 nz;

        slice->uv_u0 = cx;
        slice->uv_v0 = cz;
        slice->uv_u1 = px;
        slice->uv_v1 = pz;

        angle = (f32)(i + 1);
        angle *= 3.14159274f;
        angle *= 2.0f;
        angle *= 0.125f;
        angle -= 0.3926990926f;
        s = fsin(angle);
        c = fcos(angle);
        nx = cx + (s32)((s * fwd_z + c * fwd_x) * 0.45f * 4096.0f);
        nz = cz - (s32)(-(c * fwd_z - s * fwd_x) * 0.45f * 4096.0f);
        px = nx;
        pz = nz;

        slice->uv_u2 = nx;
        slice->uv_v2 = nz;
        slice->alpha = (u8)(fade_alpha * 210.0f);
        slice++;
    }
}

void hud_craft_radar_blips_update(CraftRadarBlips *radar, CraftVec3 *player_pos) {

    s32 iter;
    s32 min_x;
    s32 max_x;
    s32 min_z;
    s32 max_z;
    f32 cx;
    f32 cz;
    s32 count;
    s32 rule_idx;

    cx = player_pos->x * radar->world_scale_x;
    cz = player_pos->z * radar->world_scale_z;
    rule_idx = 0;
    min_x = (s32)(cx - 28.8f);
    max_x = (s32)(cx + 28.8f);
    min_z = (s32)(cz - 28.8f);
    max_z = (s32)(cz + 28.8f);

    count = 0;
    while (k_hud_craft_radar_rules[rule_idx] != INVALID_IDX_U8 && count < 64) {
        u8 base_col = k_hud_craft_radar_rules[rule_idx + 1];
        s32 ent_id = actor_list_iter_begin(g_entity_type_lists[k_hud_craft_radar_rules[rule_idx]], &iter);

        while (ent_id != INVALID_IDX_U16) {
            CraftEnt *ent = actor_get_entry(ent_id);
            if (ent != NULL && F5_PTR_GET(ent->pos, CraftVec3) != NULL) {
                s32 ex = (s32)(F5_PTR_GET(ent->pos, CraftVec3)->x * radar->world_scale_x - 1.0f);
                s32 ez = (s32)(F5_PTR_GET(ent->pos, CraftVec3)->z * radar->world_scale_z - 1.0f);
                if (ex > min_x && ex < max_x && ez > min_z && ez < max_z) {
                    s32 off = ((ex & RADAR_ROW_MASK) >> 1) | ((ez & RADAR_ROW_MASK) << 5);
                    u8 col;
                    radar->blips[count].offset = off;
                    radar->blips[count].b0 = radar->tex[off];
                    radar->blips[count].b1 = radar->tex[(off + 1) & RADAR_TEX_ADDR_MASK];
                    radar->blips[count].b2 = radar->tex[(off + RADAR_ROW_STRIDE) & RADAR_TEX_ADDR_MASK];
                    radar->blips[count].b3 = radar->tex[(off + RADAR_ROW_STRIDE + 1) & RADAR_TEX_ADDR_MASK];

                    if (ent->flags & RADAR_ENT_FLAG_BLINK) {
                        if (g_hud_craft_radar_blink_enable == 0) {
                            ent->flags &= ~RADAR_ENT_FLAG_BLINK;
                        }
                        col = (g_hud_craft_radar_blink_phase != 0) ? RADAR_BLIP_COL_BLINK : base_col;
                    } else {
                        col = base_col;
                    }

                    if (col == RADAR_BLIP_COL_SINGLE) {
                        if (ex & 1) {
                            radar->tex[off] = (radar->tex[off] & RADAR_NIBBLE_HI_MASK) | RADAR_BLIP_COL_SINGLE;
                        } else {
                            radar->tex[off] = (radar->tex[off] & RADAR_NIBBLE_LO_MASK) | RADAR_BLIP_COL_SINGLE_HI;
                        }
                    } else {
                        u8 *tex_cell = &radar->tex[off];
                        if (ex & 1) {
                            *tex_cell = col | (*tex_cell & RADAR_NIBBLE_HI_MASK);
                            off = (off + 1) & RADAR_TEX_ADDR_MASK;
                            radar->tex[off] = (radar->tex[off] & RADAR_NIBBLE_LO_MASK) | (col << 4);
                            off = (off + RADAR_COL_BYTE_MASK) & RADAR_TEX_ADDR_MASK;
                            radar->tex[off] = col | (radar->tex[off] & RADAR_NIBBLE_HI_MASK);
                            off = (off + 1) & RADAR_TEX_ADDR_MASK;
                            radar->tex[off] = (radar->tex[off] & RADAR_NIBBLE_LO_MASK) | (col << 4);
                        } else {
                            s32 both = col | (col << 4);
                            *tex_cell = both;
                            radar->tex[(off + RADAR_ROW_STRIDE) & RADAR_TEX_ADDR_MASK] = both;
                        }
                    }

                    count++;
                    if (count >= 64) {
                        break;
                    }
                }
            }
            ent_id = actor_list_iter_next(&iter);
        }
        g_hud_craft_radar_rule_flags.signed_flags[rule_idx >> 1] = 0;
        rule_idx += 2;
    }

    radar->num_blips = count;
}

static __inline__ s32 decode_flag(s32 raw) {
    if (raw != 0 && (raw & SCRIPT_REF_LOW16_MASK) != INVALID_IDX_U16) {
        if ((raw >> 16) == 2) {
            return raw & SCRIPT_REF_ID_MASK;
        }
        return (raw & SCRIPT_REF_ID_MASK) + 0x80;
    }
    return 0;
}

static __inline__ s32 test_flag(s32 id) {
    if ((u32)(id - 1) < SCRIPT_FLAG_MAX_COUNT) {
        return (g_script_flags[(id >> 5) & 3] & (1 << (id & SCRIPT_FLAG_WORD_MASK))) != 0;
    }
    return ai_difficulty_to_index(id - 0x80);
}

static __inline__ s32 decode_var(s32 raw) {
    s32 is_var = (raw != 0 && (raw & SCRIPT_REF_LOW16_MASK) != INVALID_IDX_U16 && (raw >> 16) == 3);
    if (is_var) {
        return raw & SCRIPT_REF_ID_MASK;
    }
    return 0;
}

static __inline__ s32 get_var(s32 id) {
    return g_script_vars[id & SCRIPT_REF_ID_MASK];
}

static __inline__ s32 has_ent_id(s32 raw) {
    s32 res = 0;
    if (raw != 0) {
        res = (raw & SCRIPT_REF_LOW16_MASK) != INVALID_IDX_U16;
    }
    return res;
}

void hud_craft_radar_object_update(CraftRadarRuleObj *radar, Vec3f *player_pos, void *unused_fwd, f32 dt) {

    Vec3Pad diff;
    s32 best_idx = -1;
    f32 best_dsq;
    f32 dsq;
    s32 i;
    s32 v;

    (void)unused_fwd;
    for (i = 0; i < g_hud_craft_waypoint_count; i++) {
        Waypoint *wp = F5_PTR_GET(g_hud_craft_waypoint_ptrs[i], Waypoint);
        s32 ok = 1;
        v = decode_flag(wp->en_flag);
        if (v != 0) {
            if (!test_flag(v)) {
                ok = 0;
            }
        }
        if (ok != 0) {
            v = decode_var(wp->en_var);
            if (v != 0) {
                v = get_var(v);
                switch (wp->en_op) {
                    case SCRIPT_CMP_EQ: ok = (v == wp->en_val);
                    break;
                    case SCRIPT_CMP_NE: ok = (v != wp->en_val);
                    break;
                    case SCRIPT_CMP_LT: ok = (v < wp->en_val);
                    break;
                    case SCRIPT_CMP_LE: ok = (v <= wp->en_val);
                    break;
                    case SCRIPT_CMP_GT: ok = (v > wp->en_val);
                    break;
                    case SCRIPT_CMP_GE: ok = (v >= wp->en_val);
                    break;
                }
            }
        }
        if (ok != 0) {
            v = decode_flag(wp->dis_flag);
            if (v != 0) {
                if (test_flag(v)) {
                    ok = 0;
                }
            }
        }
        if (ok != 0) {
            v = decode_var(wp->dis_var);
            if (v != 0) {
                v = get_var(v);
                switch (wp->dis_op) {
                    case SCRIPT_CMP_EQ: ok = (v != wp->dis_val);
                    break;
                    case SCRIPT_CMP_NE: ok = (v == wp->dis_val);
                    break;
                    case SCRIPT_CMP_LT: ok = (v >= wp->dis_val);
                    break;
                    case SCRIPT_CMP_LE: ok = (v > wp->dis_val);
                    break;
                    case SCRIPT_CMP_GT: ok = (v <= wp->dis_val);
                    break;
                    case SCRIPT_CMP_GE: ok = (v < wp->dis_val);
                    break;
                }
            }
        }

        if (ok != 0) {
            if (has_ent_id(wp->ent_id)) {
                CraftLevelEntity *ent = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_level_data, CraftEntityList)->ents, CraftLevelEntity *), wp->ent_id - 1, CraftLevelEntity);
                Vec3f *ep;
                if (ent->flags != INVALID_IDX_U16 && (ep = actor_get_pose(ent->flags)) != NULL) {
                    wp->pos = *ep;
                } else {
                    wp->pos = ent->pos;
                }
            }
            diff.v.x = wp->pos.x - player_pos->x;
            diff.v.z = wp->pos.z - player_pos->z;
            dsq = diff.v.x * diff.v.x + diff.v.z * diff.v.z;
            if (best_idx < 0 || dsq < best_dsq) {
                best_idx = i;
                best_dsq = dsq;
            }
        } else {
            if (i == radar->index) {
                radar->index = -1;
            }
        }
    }

    if (radar->index >= 0) {
        if (best_idx != radar->index) {
            Waypoint *cur = F5_PTR_GET(g_hud_craft_waypoint_ptrs[radar->index], Waypoint);
            diff.v.x = cur->pos.x - player_pos->x;
            diff.v.z = cur->pos.z - player_pos->z;
            dsq = diff.v.x * diff.v.x + diff.v.z * diff.v.z;
            dsq *= 1.5625f;
            if (best_idx >= 0 && best_dsq < dsq) {
                radar->index = best_idx;
                radar->scale_d = 0.0f;
            }
        } else {
            if (best_idx >= 0) {
                goto have_target;
            }
            radar->index = best_idx;
            radar->scale_d = 0.0f;
        }
    } else {
        radar->index = best_idx;
        radar->scale_d = 0.0f;
    }

    if (radar->index >= 0) {
        Waypoint *cur;
    have_target:
        cur = F5_PTR_GET(g_hud_craft_waypoint_ptrs[radar->index], Waypoint);
        diff.v.x = cur->pos.x - player_pos->x;
        diff.v.z = cur->pos.z - player_pos->z;
        dsq = sqrtf(diff.v.x * diff.v.x + diff.v.z * diff.v.z);
        if (dsq > g_hud_craft_radar_distance_near) {
            if (dsq > g_hud_craft_radar_distance_far) {
                dsq = g_hud_craft_radar_distance_far;
            }
            dsq = 1.0f - ((dsq - g_hud_craft_radar_distance_near) / (g_hud_craft_radar_distance_far - g_hud_craft_radar_distance_near));
            radar->scale_a = math_scalar_util_1(diff.v.x, diff.v.z) * RAD2DEG_F;
            radar->scale_b = (dsq * 145.0f) + 15.0f;
            radar->scale_c = (1.0f - dsq) * dt;
            return;
        }
    }
    radar->scale_c = 0.0f;
}

static __inline__ f32 fracf(f32 x) {
    return x - (f32)(s32)x;
}

static __inline__ s32 mod8(s32 x) {
    return x % 8;
}

void hud_craft_shield_update(ShieldObj *radar, void *unused, f32 fwd_x, f32 fwd_z) {
    CraftColorRGBA8 col;
    ShieldQuad *quad;
    s32 count;
    ShieldVtx *verts;

    quad = &radar->last_quad;
    count = 0;
    verts = F5_PTR_GET(radar->verts, ShieldVtx);

    if (radar->alpha_scale > 0.0f) {
        f32 phase_val;
        f32 start_ang;
        f32 end_ang;
        f32 total_span;
        f32 cur_span;

        if (radar->timer < 1.0f) {
            phase_val = (sinf(2.0f * (radar->timer * 3.0f) * PI_F - HALF_PI_F) + 1.0f) * 0.5f;
            col.r = (u8)(255 + (s32)(phase_val * (f32)(255 - 255)));
            col.g = (u8)(143 + (s32)(phase_val * (f32)(220 - 143)));
            col.b = (u8)(32 + (s32)(phase_val * (f32)(220 - 32)));
            phase_val = radar->timer / (1.0f / 3.0f);
            if (phase_val < 1.0f) {
                col.a = (u8)(phase_val * 255.0f);
            } else {
                col.a = 255;
            }
        } else {
            col.r = 255;
            col.g = 143;
            col.b = 32;
            col.a = 255;
        }

        col.a = (u8)((f32)col.a * radar->alpha_scale);

        if (fwd_z > 0.0f) {
            phase_val = math_scalar_util(fwd_x);
        } else {
            phase_val = PI_F - math_scalar_util(fwd_x);
        }

        start_ang = float_fmod_wrap(((radar->angle_center - radar->angle_half) * DEG2RAD_F + 12.566371f) - phase_val, TWO_PI_F);
        end_ang = float_fmod_wrap(((radar->angle_center + radar->angle_half) * DEG2RAD_F + 12.566371f) - phase_val, TWO_PI_F);
        if (end_ang < start_ang) {
            end_ang += TWO_PI_F;
        }

        cur_span = 0.0f;
        start_ang /= 0.7853982f;
        end_ang /= 0.7853982f;
        total_span = end_ang - start_ang;

        while (start_ang < end_ang) {
            f32 frac = start_ang + 0.5f;
            s32 vert0;
            s32 vert0_next;
            s32 vert1;
            f32 step;

            frac -= (f32)(s32)frac;
            vert0 = ((s32)(start_ang + 0.5f)) % 8;
            quad->vtx0 = vert0;
            vert0_next = vert0 + 1;
            vert1 = mod8(vert0_next);
            quad->vtx1 = vert1;

            if (count == 0) {
                verts[8].x = verts[vert0].x + (s32)((f32)(verts[vert1].x - verts[vert0].x) * frac);
                verts[8].y = verts[vert0].y + (s32)((f32)(verts[vert1].y - verts[vert0].y) * frac);
                verts[8].z = verts[vert0].z + (s32)((f32)(verts[vert1].z - verts[vert0].z) * frac);
                quad->vtx0 = 8;
            }
            if (((u32)vert0_next << 1) & 1U) {
                radar->quad_count = vert0_next;
            }

            quad->uv_u0 = (s16)(s32)((cur_span / total_span) * 4096.0f);
            step = 1.0f - frac;
            cur_span += step;
            if (cur_span > total_span) {
                cur_span = total_span;
            }
            quad->uv_u1 = (s16)(s32)((cur_span / total_span) * 4096.0f);

            start_ang += step;
            if (start_ang > end_ang) {
                s32 off1;
                ShieldVtx *vtx_hi;
                s32 off0;
                ShieldVtx *vtx_lo;
                u32 blk5;

                frac = end_ang + 0.5f;
                frac -= (f32)(s32)frac;
                off1 = vert1 << 3;
                off0 = vert0 << 3;
                vtx_lo = (ShieldVtx *)(off0 + (unsigned long)verts);
                vtx_hi = (ShieldVtx *)(off1 + (unsigned long)verts);
                blk5 = (u32)vtx_lo ^ 3U;
                verts[9].x = (s32)((f32)(vtx_hi->x - vtx_lo->x) * frac) + vtx_lo->x;
                verts[9].y = (s32)((f32)(vtx_hi->y - vtx_lo->y) * frac) + vtx_lo->y;
                verts[9].z = (s32)((f32)(vtx_hi->z - vtx_lo->z) * frac) + vtx_lo->z;
                start_ang = end_ang;
                quad->vtx1 = 9;
                if ((blk5 << 1) & 1U) {
                    do {
                        radar->quad_count = vtx_lo->x + (s32)blk5;
                    } while (0);
                }
            }

            quad->color = col;
            count++;
            quad--;
            if (count >= 8) {
                break;
            }
        }
    }

    F5_PTR_SET(radar->quad_start, ShieldQuad, quad + 1);
    radar->quad_count = count + 8;
}

f32 hud_craft_arg_eval(CraftArgState *craft) {

    CraftSubRadar *sub = F5_PTR_GET(F5_PTR(CraftGlobalRadar, g_player_ship)->sub, CraftSubRadar);
    f32 angle = math_scalar_util_1(sub->scale_x, sub->scale_y) * RAD2DEG_F;
    f32 diff;

    if (craft->scale_b == 0.0f) {
        return 1.0f;
    }
    diff = fabsf(craft->scale_a - angle);
    if (diff < 30.0f) {
        if (diff < 10.0f) {
            return 1.0f;
        }
        return 1.0f - (diff - 10.0f) / 20.0f;
    }
    return 0.0f;
}

void hud_craft_radar_reset(CraftRadarReset *radar) {

    CraftEntState *st = F5_PTR_GET(F5_PTR(CraftPlayer, g_player_ship)->state, CraftEntState);
    s32 i;
    s32 px;
    s32 pz;
    f32 len;
    f32 scale;

    for (i = radar->num_blips - 1; i >= 0; i--) {
        u16 off = radar->blips[i].offset;
        radar->tex[off] = radar->blips[i].b0;
        radar->tex[(off + 1) & RADAR_TEX_ADDR_MASK] = radar->blips[i].b1;
        radar->tex[(off + RADAR_ROW_STRIDE) & RADAR_TEX_ADDR_MASK] = radar->blips[i].b2;
        radar->tex[(off + RADAR_ROW_STRIDE + 1) & RADAR_TEX_ADDR_MASK] = radar->blips[i].b3;
    }

    radar->num_blips = 0;
    px = (s32)(st->pos.x * radar->world_scale_x) & ~1;
    pz = (s32)(st->pos.z * radar->world_scale_z) & ~1;

    if (px < radar->center_x) {
        if (g_is_indoor_sector_level != 0) {
            hud_craft_minimap_update(radar, radar->center_x - 32);
        } else {
            hud_craft_minimap_init(radar, radar->center_x - 32);
        }
        radar->center_x -= 2;
    } else if (px > radar->center_x) {
        if (g_is_indoor_sector_level != 0) {
            hud_craft_minimap_update(radar, radar->center_x + 32);
        } else {
            hud_craft_minimap_init(radar, radar->center_x + 32);
        }
        radar->center_x += 2;
    }

    if (pz < radar->center_z) {
        if (g_is_indoor_sector_level != 0) {
            hud_craft_radar_update(radar, radar->center_z - 32);
        } else {
            hud_craft_radar_init(radar, radar->center_z - 32);
        }
        radar->center_z -= 2;
    } else if (pz > radar->center_z) {
        if (g_is_indoor_sector_level != 0) {
            hud_craft_radar_update(radar, radar->center_z + 32);
        } else {
            hud_craft_radar_init(radar, radar->center_z + 32);
        }
        radar->center_z += 2;
    }

    F5_PTR_SET(radar->model, void, radar->data);
    len = sqrtf(st->fwd.x * st->fwd.x + st->fwd.z * st->fwd.z);
    radar->mat_dst = radar->mat_src;

    scale = g_hud_craft_fade;
    hud_craft_radar_rotate(radar, st, st->fwd.x / len, st->fwd.z / len, scale);
    hud_craft_radar_object_update(radar, st, &st->fwd, scale);
    hud_craft_shield_update(radar, st, st->fwd.x / len, st->fwd.z / len);
    hud_craft_radar_blips_update(radar, st);
    hud_craft_mem_copy((u32)radar->flags, radar);
}

void hud_craft_radar_clear(void) {

    CraftRadarState *radar;
    CraftEntState *ship_state;
    s32 i;

    radar = ((CraftRadarState *)F5_PTR_GET(g_hud_craft_radar_obj, void));
    ship_state = F5_PTR_GET(F5_PTR(CraftPlayer, g_player_ship)->state, CraftEntState);
    radar->flags = (s32)(ship_state->pos.x * radar->scale_b) & ~1;
    radar->state = (s32)(ship_state->pos.z * radar->scale_c) & ~1;
    if (g_is_indoor_sector_level != 0) {
        for (i = -RADAR_HALF_SPAN; i < RADAR_HALF_SPAN; i += 2) {
            hud_craft_minimap_update(radar, radar->flags + i);
        }
    } else if (g_has_heightmap_terrain != 0) {
        for (i = -RADAR_HALF_SPAN; i < RADAR_HALF_SPAN; i += 2) {
            hud_craft_minimap_init(radar, radar->flags + i);
        }
    } else {
        mem_zero_dcache(radar, RADAR_TEX_SIZE);
    }
    radar->count = 0;
    hud_craft_mem_copy(F5_PTR_GET(radar->tex, void), radar);
    radar->index = -1;
    radar->scale_a = 0;
}

u16 hud_craft_radar_flags_a(s32 rule_id) {

    s32 i = 0;

    while (k_hud_craft_radar_rules[i] != INVALID_IDX_U8 && k_hud_craft_radar_rules[i] != rule_id) {
        i += 2;
    }
    if (k_hud_craft_radar_rules[i] != INVALID_IDX_U8) {
        return g_hud_craft_radar_rule_flags.unsigned_flags[i >> 1];
    }
    return 0;
}

u8 hud_craft_radar_flags_b(CraftRadarState *radar) {
    return radar->flags2;
}

void hud_craft_radar_emit_update(ShieldObj *radar, f32 dt) {
    f32 timer;
    f32 radar_blink;

    timer = radar->timer;
    if (timer < 1.0f) {
        radar->timer = timer + dt;
    }
    radar_blink = g_hud_craft_radar_blink_t - dt;
    g_hud_craft_radar_blink_t = radar_blink;
    if (radar_blink < 0.0f) {
        g_hud_craft_radar_blink_enable = 0;
        g_hud_craft_radar_blink_phase = 0;
        return;
    }
    g_hud_craft_radar_blink_phase = (s32) (radar_blink * 4.0f) & 1;
}

void hud_craft_script_a(void) {
    g_hud_craft_waypoint_count = 0;
}

void hud_craft_script_b(Waypoint *waypoint) {

    s16 wp_idx;

    wp_idx = g_hud_craft_waypoint_count;
    if (wp_idx < RADAR_MAX_WAYPOINTS) {
        g_hud_craft_waypoint_count = (u16) g_hud_craft_waypoint_count + 1;
        F5_PTR_SET(g_hud_craft_waypoint_ptrs[wp_idx], Waypoint, waypoint);
    }
}

void hud_craft_script_c(CraftLevelEntity *level_obj) {

    s32 actor_id;
    CraftEnt *actor_entry;

    actor_id = level_obj->flags;
    if (actor_id != INVALID_IDX_U16) {
        actor_entry = actor_get_entry(actor_id);
        if (actor_entry != NULL) {
            g_hud_craft_radar_blink_enable = 1;
            g_hud_craft_radar_blink_phase = 1;
            g_hud_craft_radar_blink_t = 2.0f;
            actor_entry->flags = (u16)(actor_entry->flags | RADAR_ENT_FLAG_BLINK);
        }
    }
}

void hud_craft_mem_copy(u8 *dst, u8 *src) {
    s32 y;
    s32 x;
    u16 stride;

    y = 0;
    stride = RADAR_ROW_STRIDE;
    for (; y < 64; y++) {
        s32 xor_mask = (y & 1) << 2;
        for (x = 0; x < stride; x++) {
            dst[x ^ xor_mask] = *src++;
        }
        x = ((u32)src) & 1;
        if (x > 1) {
            stride = 0;
        }
        dst += stride;
    }
}
