/* Merged Pure-C TU: overlay/ui/ui_credits (4 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "n64_pad.h"
#include "f5_shared_types.h"

typedef enum CreditsScreenState {
    CREDITS_SCREEN_ACTIVE   = 0,
    CREDITS_SCREEN_FADE_OUT = 1
} CreditsScreenState;
typedef struct BfLayerRec {
    /* 0x00 */ u8 pad_00[0x4];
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
typedef struct BfTextPageObj {
    /* 0x00 */ u8 pad_00[0xC];
               F5_PTR_CELL(BfLayerRec) layer;
    /* 0x10 */ u8 pad_10[0x24];
} BfTextPageObj;
typedef struct BfCaptionPair {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} BfCaptionPair;
typedef struct BfCaptionRec {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u16 count;
    /* 0x06 */ u8 pad_06[0x6];
               F5_PTR_CELL(BfCaptionPair) coords;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ u8 pad_1c[0x4];
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x10];
} BfCaptionRec;
typedef struct BfLineMetricsSub {
    /* 0x00 */ u8 pad_00[0x2F];
    /* 0x2F */ s8 line_height_pad;
} BfLineMetricsSub;
typedef struct BfCaptionCtx {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 line_h;
    /* 0x05 */ u8 pad_05[0xF];
               F5_PTR_CELL(BfCaptionRec) recs;
    /* 0x18 */ u8 pad_18[0x14];
               F5_PTR_CELL(BfLineMetricsSub) sub_ctx;
} BfCaptionCtx;
typedef struct BfCreditsCtx {
    /* 0x00 */ F5_PTR_CELL(u8) text_cursor_ptr;
    /* 0x04 */ F5_PTR_CELL(u8) text_base_ptr;
    /* 0x08 */ f32 step_timer;
    /* 0x0C */ f32 fade_alpha;
    /* 0x10 */ u32 chan_ready_mask;
    /* 0x14 */ u8 step_state;
    /* 0x15 */ u8 alloc_pending_flag;
    /* 0x16 */ u8 done_flag;
    /* 0x17 */ u8 pad_17;
               F5_PTR_CELL(u8) line_buf_0;
               F5_PTR_CELL(u8) line_buf_1;
               F5_PTR_CELL(u8) line_bufs[14];
    /* 0x58 */ f32 scroll_pos;
    /* 0x5C */ f32 scroll_speed;
} BfCreditsCtx;
typedef struct BfCanvasCtx {
    /* 0x00 */ u8 pad_00[0x8];
               F5_PTR_CELL(void) layer_head;
               F5_PTR_CELL(void) layer_rec_ptr;
} BfCanvasCtx;
typedef enum CreditsStepState {
    CREDITS_STEP_LAYOUT_PAGE = 0,
    CREDITS_STEP_FADE_IN     = 1,
    CREDITS_STEP_HOLD        = 2,
    CREDITS_STEP_FADE_OUT    = 3,
    CREDITS_STEP_SCROLL      = 4
} CreditsStepState;
typedef struct ScaleTbl {
    f32 v[16];
} ScaleTbl;
typedef struct BfCreditsScrollCtx
{
    F5_PTR_CELL(u8) text_cursor_ptr;
    F5_PTR_CELL(u8) text_base_ptr;
    f32 step_timer;
    f32 fade_alpha;
    u32 chan_ready_mask;
    u8 step_state;
    u8 alloc_pending_flag;
    u8 done_flag;
    u8 pad_17;
    F5_PTR_CELL(u8) line_buf_0;
    F5_PTR_CELL(u8) line_buf_1;
    F5_PTR_CELL(u8) line_bufs[14];
    f32 scroll_pos;
    f32 scroll_speed;
} BfCreditsScrollCtx;

extern F5_PTR_CELL(void) g_credits_layer_list;
extern F5_PTR_CELL(BfTextPageObj) g_credits_backdrop;
extern F5_PTR_CELL(BfLayerRec) g_credits_mask_layer;
extern u8 g_credits_exit_requested;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern BfCanvasCtx g_ui_canvas_ctx;
extern F5_PTR_CELL(BfCaptionCtx) g_font_banks[4];
extern u8 k_credits_font_rgb[];
extern F5_PTR_CELL(u8) k_credits_font_bank_id;

extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void render_state_operand_a_select_from_table(s32);
extern void render_state_operand_b_select_from_table(s32);
extern void *fade_record_create(u16);
extern BfTextPageObj *backdrop_jpeg_create(const char *, s32, s16, s16, s16, s16);
extern void ui_layer_list_insert_sorted(void *, BfLayerRec *, u8);
extern BfTextPageObj *backdrop_load_tiled(const char *, s32, s32, u8);
extern s32 save_unlock_flag_get(s32);
extern void ui_music_start(s32);
extern f32 frame_timer_step_dt(void);
extern s32 pad_records_pump(void);
extern void pad_button_states_update(void);
extern s32 input_pressed_buttons(u8);
extern void sndVolume(s32, s32, s32);
extern f32 math_ease_in_out_quad(f32);
extern void dc0_retry_wait(void);
extern void *ui_layer_list_build_active_chain(void *, s32);
extern void ring_cursor_zeroer(void);
extern void dl_segment_begin(BfCanvasCtx *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8);
extern void save_unlock_flag_set(s32);
extern void ui_screen_end(void);
extern void mem_zero_dcache(void *, s32);
extern void font_bank_init(void *, u16, u16, u16);
extern void font_bank_register_layers(u16, u8);
extern void font_slot_set_alpha(s32, s32, s32);
extern void font_set_layout_params(u8, s16, s16);
extern f32 font_slot_set_centered_scale(u16, u16, f32);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
BfCreditsCtx *credits_fonts_init(void);
void credits_update(BfCreditsCtx *credits, f32 master_alpha, f32 dt);
s32 credits_layout_page(BfCreditsCtx *credits);
s32 credits_scroll_step(BfCreditsScrollCtx *credits, f32 dt);
void credits_scroll_buffers_alloc(BfCreditsCtx *credits);

const u32 k_str_credits_text[1092] = {
    0x236D3A30U, 0x23733A31U, 0x436F2D44U, 0x65736967U, 0x6E656420U, 0x616E6420U, 0x44657665U, 0x6C6F7065U,
    0x64206279U, 0x23733A30U, 0x46616374U, 0x6F722035U, 0x20616E64U, 0x204C7563U, 0x61734172U, 0x74732323U,
    0x3A382373U, 0x3A312367U, 0x3A322365U, 0x3A325072U, 0x6F6A6563U, 0x74204C65U, 0x61646572U, 0x23733A30U,
    0x42726574U, 0x7420546FU, 0x73746923U, 0x733A314CU, 0x75636173U, 0x41727473U, 0x23733A31U, 0x23653A31U,
    0x4C656164U, 0x2050726FU, 0x6772616DU, 0x6D657223U, 0x733A3048U, 0x6F6C6765U, 0x72205363U, 0x686D6964U,
    0x7423733AU, 0x31466163U, 0x746F7220U, 0x3523233AU, 0x38236323U, 0x733A3123U, 0x673A3223U, 0x653A320AU,
    0x4C656164U, 0x204C6576U, 0x656C2044U, 0x65736967U, 0x6E657223U, 0x733A3044U, 0x756E6361U, 0x6E204272U,
    0x6F776E23U, 0x733A314CU, 0x75636173U, 0x41727473U, 0x23733A31U, 0x23653A31U, 0x50726F67U, 0x72616D6DU,
    0x65727323U, 0x733A304DU, 0x696B6520U, 0x4B656974U, 0x680A5369U, 0x676D756EU, 0x64205669U, 0x6B23733AU,
    0x31466163U, 0x746F7220U, 0x3523233AU, 0x38236323U, 0x733A3123U, 0x673A3223U, 0x653A324CU, 0x6576656CU,
    0x20446573U, 0x69676E20U, 0x616E6420U, 0x53637269U, 0x7074696EU, 0x6723733AU, 0x30526565U, 0x64204465U,
    0x726C6574U, 0x680A5869U, 0x616E6720U, 0x446F6E67U, 0x205A6F75U, 0x0A47656FU, 0x6666204AU, 0x6F6E6573U,
    0x0A446F6EU, 0x20536965U, 0x6C6B650AU, 0x4D696368U, 0x61656C20U, 0x4C696368U, 0x740A4A6FU, 0x686E2046U,
    0x65696C23U, 0x733A314CU, 0x75636173U, 0x41727473U, 0x23733A31U, 0x23653A31U, 0x0A0A546FU, 0x6F6C2050U,
    0x726F6772U, 0x616D6D65U, 0x72732C0AU, 0x41727420U, 0x506F7374U, 0x2D50726FU, 0x64756374U, 0x696F6E2CU,
    0x0A616E64U, 0x20546563U, 0x686E6963U, 0x616C204CU, 0x69616973U, 0x6F6E2373U, 0x3A304272U, 0x69616E20U,
    0x442E204BU, 0x72756567U, 0x65720A44U, 0x65616E20U, 0x47696265U, 0x72736F6EU, 0x23733A31U, 0x46616374U,
    0x6F722035U, 0x23233A38U, 0x23632373U, 0x3A312367U, 0x3A322365U, 0x3A324164U, 0x64697469U, 0x6F6E616CU,
    0x204C6576U, 0x656C2044U, 0x65736967U, 0x6E23733AU, 0x304D696BU, 0x65205775U, 0x0A4D696BU, 0x65204469U,
    0x6C6C6F6EU, 0x0A4A6F73U, 0x65706820U, 0x43686961U, 0x6E672373U, 0x3A314C75U, 0x63617341U, 0x72747323U,
    0x733A3123U, 0x653A3141U, 0x64646974U, 0x696F6E61U, 0x6C205072U, 0x6F677261U, 0x6D6D696EU, 0x6723733AU,
    0x30466C6FU, 0x7269616EU, 0x20536175U, 0x65720A4AU, 0x656E7320U, 0x50657465U, 0x7273616DU, 0x0A54686FU,
    0x6D617320U, 0x456E6765U, 0x6C23733AU, 0x31466163U, 0x746F7220U, 0x3523233AU, 0x38236323U, 0x733A3123U,
    0x673A3223U, 0x653A320AU, 0x4C656164U, 0x20417274U, 0x69737423U, 0x733A304CU, 0x796E6E65U, 0x20477572U,
    0x6123733AU, 0x314C7563U, 0x61734172U, 0x74732373U, 0x3A312365U, 0x3A314C65U, 0x76656C20U, 0x44657369U,
    0x676E2026U, 0x20437574U, 0x2D536365U, 0x6E650A50U, 0x6F73742DU, 0x50726F64U, 0x75637469U, 0x6F6E2373U,
    0x3A304368U, 0x72697320U, 0x4B6C6965U, 0x23733A31U, 0x46616374U, 0x6F722035U, 0x23233A38U, 0x23632373U,
    0x3A312367U, 0x3A322365U, 0x3A324172U, 0x74697374U, 0x7323733AU, 0x30446176U, 0x69642052U, 0x79616E20U,
    0x5061756CU, 0x0A506175U, 0x6C204D75U, 0x72706879U, 0x0A4D6F6CU, 0x6C79204DU, 0x656E646FU, 0x7A610A4DU,
    0x696B6520U, 0x4461636BU, 0x6F0A4173U, 0x686F7420U, 0x4D656C6BU, 0x756D6F76U, 0x0A4D6172U, 0x63696120U,
    0x54686F6DU, 0x61732373U, 0x3A314C75U, 0x63617341U, 0x72747323U, 0x733A3123U, 0x653A310AU, 0x0A416464U,
    0x6974696FU, 0x6E616C20U, 0x47726170U, 0x68696373U, 0x20262041U, 0x6E696D61U, 0x74696F6EU, 0x23733A30U,
    0x4D617269U, 0x6F205761U, 0x676E6572U, 0x0A446176U, 0x69642053U, 0x74726970U, 0x696E6973U, 0x0A426173U,
    0x7469616EU, 0x20486F70U, 0x70652373U, 0x3A314661U, 0x63746F72U, 0x20352323U, 0x3A382363U, 0x23733A31U,
    0x23673A32U, 0x23653A32U, 0x416E696DU, 0x61746F72U, 0x23733A30U, 0x52656265U, 0x63636120U, 0x50657265U,
    0x7A23733AU, 0x314C7563U, 0x61734172U, 0x74732373U, 0x3A310A53U, 0x746F7279U, 0x626F6172U, 0x64204172U,
    0x74697374U, 0x7323733AU, 0x30506175U, 0x6C20546FU, 0x706F6C6FU, 0x730A4A61U, 0x6D657320U, 0x5A68616EU,
    0x6723733AU, 0x314C7563U, 0x61734172U, 0x74732373U, 0x3A312365U, 0x3A310A0AU, 0x0A4F7269U, 0x67696E61U,
    0x6C206D75U, 0x73696320U, 0x636F6D70U, 0x6F736564U, 0x20627923U, 0x733A3043U, 0x68726973U, 0x2048FC6CU,
    0x73626563U, 0x6B23733AU, 0x31466163U, 0x746F7220U, 0x3523233AU, 0x38236323U, 0x733A3123U, 0x673A3223U,
    0x653A324CU, 0x65616420U, 0x54656368U, 0x6E696361U, 0x6C204172U, 0x74697374U, 0x23733A30U, 0x43687269U,
    0x7320446FU, 0x796C6523U, 0x733A314CU, 0x75636173U, 0x41727473U, 0x23733A31U, 0x0A546563U, 0x686E6963U,
    0x616C2041U, 0x72746973U, 0x7423733AU, 0x304A6173U, 0x6F6E2050U, 0x61746E6FU, 0x64652373U, 0x3A314C75U,
    0x63617341U, 0x72747323U, 0x733A310AU, 0x41646469U, 0x74696F6EU, 0x616C2054U, 0x6563686EU, 0x6963616CU,
    0x20417274U, 0x23733A30U, 0x4E696368U, 0x6F6C6173U, 0x20486172U, 0x74657223U, 0x733A314CU, 0x75636173U,
    0x41727473U, 0x23733A31U, 0x23653A31U, 0x0A0A0A0AU, 0x41646469U, 0x74696F6EU, 0x616C206DU, 0x75736963U,
    0x20616E64U, 0x0A617272U, 0x616E6765U, 0x6D656E74U, 0x73206279U, 0x23733A30U, 0x4A616B65U, 0x204A6163U,
    0x6F62736FU, 0x6E23733AU, 0x31466163U, 0x746F7220U, 0x3523233AU, 0x38236323U, 0x733A3123U, 0x673A3223U,
    0x653A320AU, 0x496E7465U, 0x72666163U, 0x65204172U, 0x74697374U, 0x23733A30U, 0x54686572U, 0x65736120U,
    0x50726964U, 0x656D6F72U, 0x6523733AU, 0x314C7563U, 0x61734172U, 0x74732373U, 0x3A312365U, 0x3A31536FU,
    0x756E6420U, 0x44657369U, 0x676E2C20U, 0x566F6963U, 0x65205072U, 0x6F647563U, 0x74696F6EU, 0x2C0A616EU,
    0x64204375U, 0x742D5363U, 0x656E6520U, 0x50726F64U, 0x75637469U, 0x6F6E2373U, 0x3A305275U, 0x646F6C66U,
    0x20537465U, 0x6D626572U, 0x23733A31U, 0x46616374U, 0x6F722035U, 0x23233A38U, 0x23632373U, 0x3A312367U,
    0x3A322365U, 0x3A324C65U, 0x61642054U, 0x65737465U, 0x7223733AU, 0x30436875U, 0x636B204DU, 0x63466164U,
    0x64656E23U, 0x733A314CU, 0x75636173U, 0x41727473U, 0x23733A31U, 0x0A417373U, 0x69737461U, 0x6E74204CU,
    0x65616420U, 0x54657374U, 0x65722373U, 0x3A304272U, 0x79616E20U, 0x4572636BU, 0x23733A31U, 0x4C756361U,
    0x73417274U, 0x7323733AU, 0x3123653AU, 0x310A0A50U, 0x72657369U, 0x64656E74U, 0x20262050U, 0x726F6475U,
    0x63657223U, 0x733A304AU, 0x756C6961U, 0x6E204567U, 0x67656272U, 0x65636874U, 0x23733A31U, 0x46616374U,
    0x6F722035U, 0x23233A38U, 0x23632373U, 0x3A312367U, 0x3A322365U, 0x3A325072U, 0x6F647563U, 0x74696F6EU,
    0x204D616EU, 0x61676572U, 0x23733A30U, 0x44616E20U, 0x436F6E6EU, 0x6F727323U, 0x733A314CU, 0x75636173U,
    0x41727473U, 0x23733A31U, 0x0A446972U, 0x6563746FU, 0x72206F66U, 0x2050726FU, 0x64756374U, 0x696F6E23U,
    0x733A3043U, 0x616D656CU, 0x6120422EU, 0x204D6172U, 0x74696E23U, 0x733A314CU, 0x75636173U, 0x41727473U,
    0x23733A31U, 0x23653A31U, 0x0A0A492EU, 0x532E2044U, 0x65706172U, 0x746D656EU, 0x7423733AU, 0x3052656EU,
    0x6520462EU, 0x2048656EU, 0x6B652373U, 0x3A314661U, 0x63746F72U, 0x20352323U, 0x3A382363U, 0x236D3A31U,
    0x0A0A0A0AU, 0x0A0A0A0AU, 0x0A0A0A0AU, 0x0A0A0A23U, 0x5155414CU, 0x49545920U, 0x41535355U, 0x52414E43U,
    0x450A0A0AU, 0x54657374U, 0x65727309U, 0x4A696D20U, 0x4469617AU, 0x0A094368U, 0x72697320U, 0x53757365U,
    0x6E0A094AU, 0x65666620U, 0x4461790AU, 0x09416C69U, 0x63652048U, 0x656E6465U, 0x72736F6EU, 0x0A0A0A0AU,
    0x23564F49U, 0x43450A0AU, 0x0A566F69U, 0x63652044U, 0x65706172U, 0x746D656EU, 0x74204D61U, 0x6E616765U,
    0x72094461U, 0x72726167U, 0x68204F27U, 0x46617272U, 0x656C6C0AU, 0x566F6963U, 0x65205072U, 0x6F647563U,
    0x74696F6EU, 0x20537570U, 0x65727669U, 0x736F7209U, 0x50656767U, 0x79204261U, 0x72746C65U, 0x74740A56U,
    0x6F696365U, 0x20446972U, 0x6563746FU, 0x722C2057U, 0x72697465U, 0x722C0A43U, 0x6F6E7469U, 0x6E756974U,
    0x79204578U, 0x70657274U, 0x09486164U, 0x656E2042U, 0x6C61636BU, 0x6D616E0AU, 0x566F6963U, 0x65204564U,
    0x69746F72U, 0x0948616EU, 0x73204C61U, 0x72736F6EU, 0x0A094369U, 0x6E647920U, 0x576F6E67U, 0x0A526563U,
    0x6F726469U, 0x6E672045U, 0x6E67696EU, 0x65657209U, 0x48616E73U, 0x20436872U, 0x69737469U, 0x616E2052U,
    0x65756D73U, 0x63687565U, 0x7373656CU, 0x0A0A0A0AU, 0x23564F49U, 0x43452043U, 0x4153540AU, 0x0A0A4741U,
    0x56594E20U, 0x53594B45U, 0x53094D61U, 0x74742057U, 0x616C7465U, 0x72730A43U, 0x41505441U, 0x494E204BU,
    0x41454C09U, 0x42727563U, 0x6520526FU, 0x62657274U, 0x736F6E0AU, 0x4B4F4C20U, 0x4B4F5448U, 0x41095465U,
    0x72727920U, 0x4D63476FU, 0x7665726EU, 0x0A564544U, 0x44204445U, 0x56495353U, 0x09506574U, 0x65722056U,
    0x616E2053U, 0x63686169U, 0x6B0A524FU, 0x48414E20U, 0x57415953U, 0x49444509U, 0x446F7567U, 0x20426F79U,
    0x640A5253U, 0x46204F46U, 0x46494345U, 0x52203109U, 0x526F6765U, 0x72204C2EU, 0x204A6163U, 0x6B736F6EU,
    0x0A4E4545U, 0x4B412054U, 0x49535309U, 0x416E6E69U, 0x204C6F6EU, 0x670A4144U, 0x454C4120U, 0x54594348U,
    0x45095375U, 0x73616E20U, 0x5A656C69U, 0x6E736B79U, 0x0A434150U, 0x5441494EU, 0x2050414EU, 0x414B4109U,
    0x4A656666U, 0x20436F6FU, 0x70776F6FU, 0x640A5249U, 0x43204F4CU, 0x49450943U, 0x6C696E74U, 0x2042616AU,
    0x616B6961U, 0x6E0A4241U, 0x54544C45U, 0x2044524FU, 0x49445309U, 0x4D617474U, 0x2057616CU, 0x74657273U,
    0x0A495641U, 0x52204E49U, 0x5455094AU, 0x6172696FU, 0x6E204D6FU, 0x6E726F65U, 0x0A4C5554U, 0x494E2048U,
    0x4F4C4C49U, 0x53095374U, 0x65766520U, 0x4D635061U, 0x72746C69U, 0x6E0A424FU, 0x52564F20U, 0x54484520U,
    0x48555454U, 0x09436C69U, 0x6E742042U, 0x616A616BU, 0x69616E0AU, 0x4E415252U, 0x41544F52U, 0x094A6566U,
    0x6620436FU, 0x6F70776FU, 0x6F640A52U, 0x5346204FU, 0x46464943U, 0x45522032U, 0x0953616DU, 0x616E7468U,
    0x61205061U, 0x7269730AU, 0x4E454420U, 0x47524545U, 0x4259094AU, 0x6172696FU, 0x6E204D6FU, 0x6E726F65U,
    0x0A534D45U, 0x4552205AU, 0x452D5452U, 0x494F5309U, 0x526F6765U, 0x72204C2EU, 0x204A6163U, 0x6B736F6EU,
    0x0A455343U, 0x41504545U, 0x094D6174U, 0x74205761U, 0x6C746572U, 0x730A4755U, 0x4E47414EU, 0x094A6172U,
    0x696F6E20U, 0x4D6F6E72U, 0x6F650A46U, 0x454D414CU, 0x45204641U, 0x524D4552U, 0x09537573U, 0x616E205AU,
    0x656C696EU, 0x736B790AU, 0x4D414C45U, 0x20464152U, 0x4D455209U, 0x446F7567U, 0x20426F79U, 0x640A4349U,
    0x54495A45U, 0x4E203109U, 0x50657465U, 0x72205661U, 0x6E205363U, 0x6861696BU, 0x0A434954U, 0x495A454EU,
    0x20320943U, 0x6C696E74U, 0x2042616AU, 0x616B6961U, 0x6E0A4349U, 0x54495A45U, 0x4E203309U, 0x53757361U,
    0x6E205A65U, 0x6C696E73U, 0x6B790A43U, 0x4954495AU, 0x454E2034U, 0x0953616DU, 0x616E7468U, 0x61205061U,
    0x7269730AU, 0x54524144U, 0x45522031U, 0x09546572U, 0x7279204DU, 0x63476F76U, 0x65726E0AU, 0x54524144U,
    0x45522032U, 0x09416E6EU, 0x69204C6FU, 0x6E670A0AU, 0x0A0A566FU, 0x69636573U, 0x20726563U, 0x6F726465U,
    0x64206174U, 0x094C7563U, 0x61734172U, 0x74732045U, 0x6E746572U, 0x7461696EU, 0x6D656E74U, 0x20436F2EU,
    0x204C4C43U, 0x2C0A0953U, 0x616E2052U, 0x61666165U, 0x6C2C2043U, 0x616C6966U, 0x6F726E69U, 0x610A0953U,
    0x63726565U, 0x6E4D7573U, 0x69632053U, 0x74756469U, 0x6F732C0AU, 0x09537475U, 0x64696F20U, 0x43697479U,
    0x2C204361U, 0x6C69666FU, 0x726E6961U, 0x0A0A0A0AU, 0x4F726967U, 0x696E616CU, 0x20537461U, 0x72205761U,
    0x72730A73U, 0x6F756E64U, 0x20656666U, 0x65637473U, 0x20627909U, 0x42656E20U, 0x42757274U, 0x740A0A0AU,
    0x0A237171U, 0x53746172U, 0x20576172U, 0x73204D75U, 0x73696320U, 0x436F6D70U, 0x6F736564U, 0x2062790AU,
    0x2371714AU, 0x6F686E20U, 0x57696C6CU, 0x69616D73U, 0x0A237171U, 0x28632920U, 0x5761726EU, 0x65722D54U,
    0x616D6572U, 0x6C616E65U, 0x20507562U, 0x6C697368U, 0x696E6720U, 0x436F7270U, 0x2E202620U, 0x42616E74U,
    0x6861204DU, 0x75736963U, 0x2E0A0A23U, 0x7171416CU, 0x6C207269U, 0x67687473U, 0x2061646DU, 0x696E6973U,
    0x74657265U, 0x64206279U, 0x0A237171U, 0x5761726EU, 0x65722D54U, 0x616D6572U, 0x6C616E65U, 0x20507562U,
    0x6C697368U, 0x696E6720U, 0x436F7270U, 0x2E0A2371U, 0x71416C6CU, 0x20726967U, 0x68747320U, 0x72657365U,
    0x72766564U, 0x2E202055U, 0x73656420U, 0x62792070U, 0x65726D69U, 0x7373696FU, 0x6E2E0A0AU, 0x0A0A5072U,
    0x6F647563U, 0x74696F6EU, 0x20436F6FU, 0x7264696EU, 0x61746F72U, 0x094E6174U, 0x65205363U, 0x6861756DU,
    0x62657267U, 0x0A4D616EU, 0x61676572U, 0x206F6620U, 0x41727409U, 0x4D617474U, 0x20576869U, 0x74650A4DU,
    0x616E6167U, 0x6572206FU, 0x66204C65U, 0x76656C20U, 0x44657369U, 0x676E094DU, 0x61726B20U, 0x43617274U,
    0x77726967U, 0x68740A4CU, 0x75636173U, 0x66696C6DU, 0x204C6963U, 0x656E7369U, 0x6E670948U, 0x6F776172U,
    0x6420526FU, 0x66666D61U, 0x6E0A0953U, 0x74616379U, 0x20436865U, 0x7265676FU, 0x7469730AU, 0x0944616EU,
    0x20526869U, 0x610A4469U, 0x72656374U, 0x6F72206FU, 0x66205075U, 0x626C6963U, 0x2052656CU, 0x6174696FU,
    0x6E730954U, 0x6F6D2053U, 0x61727269U, 0x730A5075U, 0x626C6963U, 0x2052656CU, 0x6174696FU, 0x6E73204DU,
    0x616E6167U, 0x65720948U, 0x65617468U, 0x65722054U, 0x77697374U, 0x20506869U, 0x6C6C6970U, 0x730A5072U,
    0x6F647563U, 0x74204D61U, 0x726B6574U, 0x696E6720U, 0x4D616E61U, 0x67657209U, 0x4A6F656CU, 0x20447265U,
    0x736B696EU, 0x0A0A4D61U, 0x6E75616CU, 0x20577269U, 0x74657273U, 0x094D696BU, 0x65204761U, 0x6C6C6F0AU,
    0x09416C69U, 0x63652048U, 0x656E6465U, 0x72736F6EU, 0x0A4D616EU, 0x75616C20U, 0x45646974U, 0x6F720950U,
    0x616D656CU, 0x61205375U, 0x6C6C6976U, 0x616E0A4DU, 0x616E7561U, 0x6C204465U, 0x7369676EU, 0x09426C69U,
    0x6E64204DU, 0x69636520U, 0x53747564U, 0x696F0A0AU, 0x5061636BU, 0x61676520U, 0x44657369U, 0x676E0942U,
    0x2E442E20U, 0x466F7820U, 0x26204672U, 0x69656E64U, 0x730A5061U, 0x636B6167U, 0x65204172U, 0x7409436CU,
    0x696E7420U, 0x596F756EU, 0x670A0A50U, 0x72657369U, 0x64656E74U, 0x0953696DU, 0x6F6E204AU, 0x65666672U,
    0x65790A0AU, 0x56696365U, 0x20507265U, 0x73696465U, 0x6E74206FU, 0x66204465U, 0x76656C6FU, 0x706D656EU,
    0x74095261U, 0x6E647920U, 0x42726565U, 0x6E0A0A0AU, 0x0A235350U, 0x45434941U, 0x4C205448U, 0x414E4B53U,
    0x0A0A2371U, 0x71416E64U, 0x72656120U, 0x56696C6CU, 0x65676173U, 0x0A0A2371U, 0x714B696DU, 0x2C204A65U,
    0x73736963U, 0x612C204BU, 0x61796C61U, 0x2C202620U, 0x4E617468U, 0x616E0A0AU, 0x23717153U, 0x68617261U,
    0x204D696CU, 0x6C65720AU, 0x0A237171U, 0x4D6F6C6CU, 0x69652042U, 0x6F65726FU, 0x0A0A2371U, 0x7153757AU,
    0x616E6E65U, 0x20486F75U, 0x73650A0AU, 0x23717153U, 0x616D616EU, 0x74686120U, 0x45626F6EU, 0x79204A6FU,
    0x6E65730AU, 0x0A237171U, 0x4D617269U, 0x6120456CU, 0x656E6120U, 0x50657265U, 0x7A20276DU, 0x616D6927U,
    0x0A0A2371U, 0x7142696CU, 0x6C204269U, 0x7862790AU, 0x0A237171U, 0x456D696CU, 0x79204775U, 0x72612028U,
    0x74686520U, 0x42657374U, 0x20476972U, 0x6C290A0AU, 0x2371714BU, 0x65617273U, 0x74656E20U, 0x4C656465U,
    0x720A0A23U, 0x71714A65U, 0x616E2C20U, 0x43686164U, 0x2026204AU, 0x2E432E20U, 0x44656E74U, 0x6F6E0A0AU,
    0x23717157U, 0x696E6E69U, 0x65204A6FU, 0x6E670A0AU, 0x23717153U, 0x6F6E6961U, 0x20506174U, 0x72696369U,
    0x61204465U, 0x6C676164U, 0x6F205669U, 0x6C6C6185U
};
const char k_str_qqsusan_heather_kimberly_sielke_qqgu[620] =
    "\n\n#qqSusan, Heather & Kimberly Sielke\n\n#qqGunda Stember\n\n#qqAnja, Philipp & Timo"
    "n\n\n#qqKlaus-Dieter Hartwig\n\n#qqBei Lei Dong\n\n#qqJudy Yeung\n\n#qqKevin, Kothesa, L"
    "uke and Elisa\n\n#qqMarcia Miller\n\n#qqKarla Moran-McFadden\n\n#qqThe Itsy Bitsy Spid"
    "er\n\n#qqSharon Erck - Happy Birthday Mom\n\n#qqKeri Miller, for being incredible\n\n#"
    "qqNorma Henderson\n\n#qqLivia Mackin\n\n#qqJohn Clover\n\n#qqlovehutt\n\n#qqAnnie J. Wil"
    "son\n\n#qqAnnie J. Schmidt\n\n#qqPit\n\n#qqTamlynn Niglio\n\n#qqKathrin & Inibikini\n\n#qq"
    "Steve Tietze, Jennifer Olsen\n\n#qqSvabar, Hak, Pybben og Onkel\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n"
    "\n\n\n\n\n~#m:0#s:1Very Special Thanks to#s:0GEORGE LUCAS#q##:4";

extern void ui_layer_list_set_visible(void *, s32, u8);
extern void *heap_alloc(u32, u16);
extern void *font_slot_set_string(u16, s32, u16, f32, f32);

static inline void credits_set_rec_r(BfCaptionRec *rec, u32 r) {
    if (r >= 0x100U) {
        r = 0xFF;
    }
    rec->color.r = r;
}

static inline void credits_set_rec_g(u8 *c, u32 g) {
    if (g >= 0x100U) {
        g = 0xFF;
    }
    c[1] = g;
}

static inline void credits_set_rec_b(u8 *c, u32 b) {
    if (b >= 0x100U) {
        b = 0xFF;
    }
    c[2] = b;
}

void ui_credits_run(void) {

    f32 mask_fade_t;
    f32 credits_alpha;
    BfCreditsCtx *credits;
    BfLayerRec *backdrop_layer;
    s32 done;
    s32 state;
    s32 allow_skip;

    ui_screen_begin(5, -1, 0, 0, 0, 0, 0, 0, 0, 0);
    render_state_operand_a_select_from_table(0);
    render_state_operand_b_select_from_table(0);
    F5_PTR_SET(g_credits_layer_list, void, fade_record_create(8));
    F5_PTR_SET(g_credits_backdrop, BfTextPageObj, backdrop_jpeg_create("credits", 2, 0x40, 0x1E, 0, 0));
    backdrop_layer = F5_PTR_GET(F5_PTR_GET(g_credits_backdrop, BfTextPageObj)->layer, BfLayerRec);
    backdrop_layer->pos_x = -320.0f;
    backdrop_layer->pos_y = -150.0f;
    backdrop_layer->flags |= 2;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_ui_fade_handle, void), backdrop_layer, 0xA);
    credits_alpha = 1.0f;
    state = CREDITS_SCREEN_ACTIVE;
    done = 0;
    ui_layer_list_set_visible(F5_PTR_GET(g_ui_fade_handle, void), backdrop_layer, 1);
    F5_PTR_SET(g_credits_mask_layer, BfLayerRec, F5_PTR_GET(backdrop_load_tiled("medal_sh", 0x40, 0x40, 1)->layer, BfLayerRec));
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->flags |= 0x02400003;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.r = 0;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.g = 0;
    mask_fade_t = 1.0f;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.b = 0;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.a = 0xFF;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_credits_layer_list, void), F5_PTR_GET(g_credits_mask_layer, BfLayerRec), 0xF);
    allow_skip = save_unlock_flag_get(0x42);
    credits = credits_fonts_init();
    ui_music_start(0x45);
    g_credits_exit_requested = 0;
    do {
        g_ui_delta_time = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        switch (state) {
        case CREDITS_SCREEN_ACTIVE:
            mask_fade_t -= g_ui_delta_time * 1.5f;
            if (mask_fade_t < 0.0f) {
                mask_fade_t = 0.0f;
            }
            credits_update(credits, credits_alpha, g_ui_delta_time);
            if (allow_skip != 0) {
                if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
                    g_credits_exit_requested = 1;
                }
            }
            if (g_credits_exit_requested != 0) {
                sndVolume(0, 0x5DC, 0xFD);
                sndVolume(0, 0x5DC, 0xFE);
                state = CREDITS_SCREEN_FADE_OUT;
            }
            break;
        case CREDITS_SCREEN_FADE_OUT:
            credits_alpha -= g_ui_delta_time;
            if (credits_alpha < 0.0f) {
                credits_alpha = 0.0f;
                done = 1;
            }
            {
                f32 channel_val;
                channel_val = credits_alpha * 255.0f;
                backdrop_layer->color.r = (channel_val < 255.0f) ? (u8)(u32)channel_val : 0xFF;
                channel_val = credits_alpha * 255.0f;
                backdrop_layer->color.g = (channel_val < 255.0f) ? (u8)(u32)channel_val : 0xFF;
                channel_val = credits_alpha * 255.0f;
                backdrop_layer->color.b = (channel_val < 255.0f) ? (u8)(u32)channel_val : 0xFF;
            }
            credits_update(credits, credits_alpha, g_ui_delta_time);
            break;
        }
        if (mask_fade_t > 0.05f) {
            f32 scale = math_ease_in_out_quad(mask_fade_t) * 3.2f;
            f32 pos = scale * -128.0f;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->scale_y = scale;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->scale_x = scale;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->pos_y = pos;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->pos_x = pos;
        }
        ui_layer_list_set_visible(F5_PTR_GET(g_credits_layer_list, void), F5_PTR_GET(g_credits_mask_layer, BfLayerRec), mask_fade_t > 0.05f);
        if (done == 1) {
            break;
        }
        dc0_retry_wait();
        F5_PTR_SET(g_ui_canvas_ctx.layer_rec_ptr, void, ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1));
        F5_PTR_SET(g_ui_canvas_ctx.layer_head, void, ui_layer_list_build_active_chain(F5_PTR_GET(g_credits_layer_list, void), -1));
        ring_cursor_zeroer();
        dl_segment_begin(&g_ui_canvas_ctx);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    } while (1);
    save_unlock_flag_set(0x42);
    ui_screen_end();
}

BfCreditsCtx *credits_fonts_init(void) {

    BfCreditsCtx *credits;
    u32 slot_idx;

    credits = heap_alloc(sizeof(BfCreditsCtx), 0U);
    mem_zero_dcache(credits, sizeof(BfCreditsCtx));
    font_bank_init(F5_PTR_GET(g_ui_fade_handle, void), 3U, 0x12U, 0x1000);
    font_bank_register_layers(3U, 0x14);
    for (slot_idx = 0; slot_idx < 0x12U; slot_idx = (slot_idx + 1) & 0xFF) {
        credits_set_rec_r(&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[slot_idx], k_credits_font_rgb[0]);
        credits_set_rec_g(&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[slot_idx].color.r, k_credits_font_rgb[1]);
        credits_set_rec_b(&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[slot_idx].color.r, k_credits_font_rgb[2]);
    }
    credits->text_base_ptr = k_credits_font_bank_id;
    credits->text_cursor_ptr = k_credits_font_bank_id;
    credits->alloc_pending_flag = 0;
    credits->step_state = CREDITS_STEP_LAYOUT_PAGE;
    credits->done_flag = 0;
    return credits;
}

void credits_update(BfCreditsCtx *credits, f32 master_alpha, f32 dt) {

    u8 i;
    u8 alpha;

    switch (credits->step_state) {
        case CREDITS_STEP_LAYOUT_PAGE:
            credits->chan_ready_mask = credits_layout_page(credits);
            if (credits->chan_ready_mask != 0) {
                for (i = 0; i < 16; i++) {
                    if (!(credits->chan_ready_mask & (1 << i))) {
                        ui_layer_list_set_visible(F5_PTR_GET(g_ui_fade_handle, void), (BfLayerRec *)&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i], 0);
                    }
                }
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_FADE_IN;
            } else if (credits->alloc_pending_flag == 1) {
                credits_scroll_buffers_alloc(credits);
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_SCROLL;
                break;
            }
            /* fallthrough */
        case CREDITS_STEP_FADE_IN:
            credits->fade_alpha += dt * 3.0f;
            if (credits->fade_alpha > 1.0f) {
                credits->fade_alpha = 1.0f;
                credits->step_state = CREDITS_STEP_HOLD;
                credits->step_timer = 7.5f;
            }
            break;
        case CREDITS_STEP_HOLD:
            credits->step_timer -= dt;
            if (credits->step_timer < 0.0f) {
                if (credits->done_flag != 0) {
                    g_credits_exit_requested = 1;
                } else {
                    credits->step_state = CREDITS_STEP_FADE_OUT;
                }
            }
            break;
        case CREDITS_STEP_FADE_OUT:
            credits->fade_alpha -= dt * 3.0f;
            if (credits->fade_alpha < 0.0f) {
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_LAYOUT_PAGE;
            }
            break;
        case CREDITS_STEP_SCROLL:
            credits->fade_alpha += dt * 0.333f;
            if (credits->fade_alpha > 1.0f) {
                credits->fade_alpha = 1.0f;
            }
            if (credits_scroll_step((BfCreditsScrollCtx *)credits, dt) != 0) {
                if (*F5_PTR_POSTINC(credits->text_cursor_ptr, u8) != '~') {
                    while (*F5_PTR_POSTINC(credits->text_cursor_ptr, u8) != '~') {
                    }
                }
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_LAYOUT_PAGE;
            }
            break;
    }

    alpha = (u8)(u32)(credits->fade_alpha * master_alpha * 255.0f);
    for (i = 0; i < 16; i++) {
        if (credits->chan_ready_mask & (1 << i)) {
            font_slot_set_alpha(3, i, alpha);
        }
    }
}

s32 credits_layout_page(BfCreditsCtx *credits) {

    u8 buf[128];
    s32 scale_idx = 0;
    ScaleTbl scales = { { 0.75f, 0.5f, 0.4f } };
    s32 done = 0;
    s32 line_idx = -1;
    s32 len = -1;
    s32 group = -1;
    s32 col = 0;
    f32 saved_y = 0.0f;
    f32 cur_y = 0.0f;
    u32 mask;
    f32 min_y;
    f32 max_y;
    u32 i;
    BfCaptionRec *rec;

    font_set_layout_params(2, 0x280, 0);

    {
        u8 c;
        while (!done) {
            c = *F5_PTR_POSTINC(credits->text_cursor_ptr, u8);
            if (c == 0) {
                credits->text_cursor_ptr = credits->text_base_ptr;
                credits->step_timer = 5.0f;
                break;
            }
            if (c == '#') {
                s32 next_line;
                s32 prev_scale;
                c = *F5_PTR_POSTINC(credits->text_cursor_ptr, u8);
                switch (c) {
                case 's':
                    prev_scale = scale_idx;
                    {
                        u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                        cursor++;
                        F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                        next_line = line_idx + 1;
                        scale_idx = *cursor - '0';
                        cursor++;
                        F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    }
                emit_line:
                    if (line_idx != -1) {
                        f32 x = -320.0f;
                        f32 new_y;
                        if (group == 2) {
                            if (col == 1) {
                                x = -448.0f;
                            }
                            if (col == group) {
                                x += 128.0f;
                            }
                        }
                        if (group == 3) {
                            if (col == 1) {
                                x -= 213.0f;
                            }
                            if (col == group) {
                                x += 213.0f;
                            }
                        }
                        font_slot_set_string(3, buf, (u16)line_idx, x, cur_y);
                        {
                            f32 h = font_slot_set_centered_scale(3, (u16)line_idx, scales.v[prev_scale]);
                            BfCaptionCtx *caption_ctx = F5_PTR_GET(g_font_banks[3], BfCaptionCtx);
                            rec = &F5_PTR_GET(caption_ctx->recs, BfCaptionRec)[line_idx];
                            new_y = rec->y - (h * scales.v[prev_scale]);
                            rec->y = new_y;
                            cur_y = new_y + ((f32)(F5_PTR_GET(rec->coords, BfCaptionPair)[rec->count - 1].y + caption_ctx->line_h) * rec->sy);
                            cur_y += scales.v[scale_idx] * 30.0f;
                        }
                    }
                    line_idx = next_line;
                    len = 0;
                    break;
                case 'p': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    u8 ch;
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    ch = *cursor;
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    cur_y += (f32)((ch - '0') * F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->line_h) * 0.5f;
                    break;
                }
                case 'g': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    saved_y = cur_y;
                    group = *cursor - '0';
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    break;
                }
                case 'e': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    cur_y = saved_y;
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    col = *cursor - '0';
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    break;
                }
                case 'l':
                    font_set_layout_params(1, 0x280, 0);
                    col = 0;
                    break;
                case 'r':
                    font_set_layout_params(0x10, 0x280, 0);
                    col = 0;
                    break;
                case 'q':
                    credits->done_flag = 1;
                    break;
                case 'c':
                    font_set_layout_params(2, 0x280, 0);
                    col = 0;
                    break;
                case 'm': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    credits->alloc_pending_flag = *cursor - '0';
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    if ((u8)credits->alloc_pending_flag == 1) {
                        return 0;
                    }
                    break;
                }
                case '#': {
                    u32 hold_secs = 0;
                    next_line = line_idx + 1;
                    F5_PTR_ADD(credits->text_cursor_ptr, u8, 1);
                    do {
                        c = *F5_PTR_POSTINC(credits->text_cursor_ptr, u8);
                        c -= '0';
                        if (c >= 10) {
                            break;
                        }
                        hold_secs = (hold_secs * 10) + c;
                    } while (1);
                    F5_PTR_ADD(credits->text_cursor_ptr, u8, -1);
                    credits->step_timer = (f32)hold_secs;
                    done = 1;
                    prev_scale = scale_idx;
                    goto emit_line;
                }
                default:
                    break;
                }
            } else {
                buf[len++] = c;
                buf[len] = '\0';
            }
        }
    }

    if (line_idx != 0) {
        if (line_idx != -1) {
            mask = (1 << line_idx) - 1;
            goto has_mask;
        }
    }
    mask = 0;
has_mask:

    min_y = 2000.0f;
    max_y = 0.0f;
    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            f32 top;
            rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i];
            top = rec->y;
            min_y = (min_y < top) ? min_y : top;
            top = ((f32)(F5_PTR_GET(rec->coords, BfCaptionPair)[rec->count - 1].y + F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->line_h) * rec->sy) + rec->y;
            max_y = (top < max_y) ? max_y : top;
        }
    }

    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i];
            rec->y -= (max_y - min_y) * 0.5f;
        }
    }

    return mask;
}


s32 credits_scroll_step(BfCreditsScrollCtx *credits, f32 dt)
{

    u8 *bufs[16];
    u16 lens[16];
    f32 ys[16];
    BfCaptionRec *rec;
    u8 i;
    u8 col;
    u8 total;
    u8 extra_cnt;
    u16 *lens_p;
    s32 in_view;
    s32 got_first;
    s32 stop;
    u8 *cursor;
    u8 c;
    f32 cur_y;
    f32 first_y;
    first_y = 0.0f;
    bufs[0] = F5_PTR_GET(credits->line_buf_0, u8);
    bufs[1] = F5_PTR_GET(credits->line_buf_1, u8);
    for (i = 2; i < 16; i++)
    {
        bufs[i] = F5_PTR_GET(credits->line_bufs[i - 2], u8);
    }

    for (i = 0; i < 16; i++)
    {
        ui_layer_list_set_visible(F5_PTR_GET(g_ui_fade_handle, void), &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i], 0);
        *bufs[i] = 0;
        lens[i] = 0;
    }

    col = 0;
    total = 2;
    extra_cnt = 2;
    in_view = 0;
    got_first = 0;
    stop = 0;
    cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
    cur_y = (-credits->scroll_pos) - 170.0f;
    while ((!stop) && ((c = *(cursor++)) != 0))
    {
        if (c == '~')
        {
            credits->alloc_pending_flag = 0;
            return 1;
        }
        if (c == '\t')
        {
            col = 1;
        }
        else
        {
            if (ys || credits)
            {
                lens_p = lens;
            }
            else
            {
                lens_p = lens;
            }
            if ((c == '#') || (c == '!'))
            {
                do
                {
                    col = extra_cnt;
                    if (in_view == 1)
                    {
                        total = ++extra_cnt;
                    }
                    ys[col] = cur_y;
                    {
                        u32 da = (u32)credits;
                        u32 db = (u32)cursor;
                        da ^= (u32)ys;
                        da += db;
                        db ^= da;
                        da += db;
                        db ^= da;
                        da += db;
                        db ^= da;
                        da += db;
                        db ^= da;
                    }
                }
                while (0);
            }
            else
                if (c == '\n')
            {
                if (in_view == 1)
                {
                    for (i = 0; i < 2; i++)
                    {
                        bufs[i][lens[i]++] = '\n';
                        bufs[i][lens[i]] = 0;
                    }

                }
                cur_y += ((f32) (F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->line_h + F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->sub_ctx, BfLineMetricsSub)->line_height_pad)) * 0.5f;
                col = 0;
                if ((cur_y >= (-170.0f)) && (cur_y <= 170.0f))
                {
                    in_view = 1;
                    if (!got_first)
                    {
                        first_y = cur_y;
                        got_first = 1;
                    }
                }
                else
                {
                    in_view = 0;
                    if (cur_y > 170.0f)
                    {
                        stop = 1;
                    }
                }
            }
            else
                if (in_view == 1)
            {
                bufs[col][lens[col]++] = c;
                bufs[col][lens_p[col]] = 0;
            }
        }
    }

    font_set_layout_params(0x10, 0, 0);
    font_slot_set_string(3, F5_PTR_GET(credits->line_buf_0, u8), 0, -7.0f, first_y);
    rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[0];
    rec->sy = 0.5f;
    rec->sx = 0.5f;
    font_set_layout_params(1, 0, 0);
    font_slot_set_string(3, F5_PTR_GET(credits->line_buf_1, u8), 1, 7.0f, first_y);
    rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[1];
    rec->sy = 0.5f;
    rec->sx = 0.5f;
    font_set_layout_params(2, 0x280, 0);
    for (i = 2; i < extra_cnt; i++)
    {
        u8 *line_str = F5_PTR_GET(credits->line_bufs[i - 2], u8);
        s32 is_big = 1;
        c = line_str[0];
        if (c == 'q')
        {
            c = line_str[1];
            if (c == 'q')
            {
                is_big = 0;
            }
        }
        if (!is_big)
        {
            line_str += 2;
        }
        font_slot_set_string(3, line_str, i, -320.0f, ys[i]);
        font_slot_set_centered_scale(3, i, (is_big) ? (0.6f) : (0.5f));
    }

    credits->chan_ready_mask = (1 << total) - 1;
    credits->scroll_pos += (dt * credits->scroll_speed) * 1.007813f;
    return 0;
}

void credits_scroll_buffers_alloc(BfCreditsCtx *credits) {

    F5_PTR_CELL(u8) *slot_ptr;
    s32 slot_idx;

    slot_idx = 0;
    slot_ptr = &credits->line_buf_0;
    do {
        if (slot_idx >= 2) {
            F5_PTR_SET(*slot_ptr, u8, heap_alloc(0x80, 0));
        }
        slot_idx += 1;
        slot_ptr += 1;
    } while (slot_idx < 0x10);
    F5_PTR_SET(credits->line_buf_0, u8, heap_alloc(0x1000, 0));
    F5_PTR_SET(credits->line_buf_1, u8, heap_alloc(0x1000, 0));
    credits->scroll_pos = 0.0f;
    credits->scroll_speed = 16.0f;
}
