/* Merged Pure-C TU: overlay/ui/ui_hangar_viewer (11 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_types.h"
#include "ovl_enums.h"
#include "n64_pad.h"
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"

typedef enum HangarCrawlState {
    HANGAR_CRAWL_INIT       = 0,
    HANGAR_CRAWL_LOGO_ZOOM  = 1,
    HANGAR_CRAWL_SCROLLING  = 2,
    HANGAR_CRAWL_PAN_PLANET = 3,
    HANGAR_CRAWL_SHIP_FLYBY = 4
} HangarCrawlState;

typedef struct {
    u8 pad_00[0x3C];
    f32 scale;
} HangarModelHdr;
typedef struct {
    u8 pad_00[0x0C];
    u32 flags;
    u8 pad_10[0x04];
    ColorRGBA color;
} HangarMat;
typedef struct {
    F5_PTR_CELL(HangarModelHdr) hdr;    /* 0x00 */
    F5_PTR_CELL(void) def;              /* 0x04 */
    u8 pad_08[0x08];
    F5_PTR_CELL(void) next;             /* 0x10 */
    u8 pad_14[0x0C];
    F5_PTR_CELL(HangarMat) mat;         /* 0x20 */
    f32 mtx[12];                        /* 0x24 */
} HangarModel;
typedef struct {
    u8 pad_00[0x10];
    f32 pos[3];                         /* 0x10 */
    f32 rot[3];                         /* 0x1C */
    f32 scale[3];                       /* 0x28 */
} HangarObjDef;
typedef struct {
    F5_PTR_CELL(const u8) name;         /* 0x00 */
    F5_PTR_CELL(HangarModel) model;     /* 0x04 */
    F5_PTR_CELL(HangarObjDef) def;      /* 0x08 */
    f32 pos[3];                         /* 0x0C */
    f32 rot[3];                         /* 0x18 */
    f32 scale[3];                       /* 0x24 */
} HangarLogoItem;
typedef struct {
    s32 count;
    F5_PTR_CELL(s32) keys;
} HangarSplineHdr;
typedef struct {
    F5_PTR_CELL(HangarModel) model;     /* 0x00 */
    f32 t;                              /* 0x04 */
    f32 volume_t;                       /* 0x08 */
    u8 emitter[0x44];                   /* 0x0C */
    s32 path_count;                     /* 0x50 */
    F5_PTR_CELL(s32) path_keys;         /* 0x54 */
    s32 path_end;                       /* 0x58 */
    Vec3f pos;                          /* 0x5C */
    Vec3f vel_dir;                      /* 0x68 */
    u8 pad_74[0x0C];
    Vec3f dir;                          /* 0x80 */
    Vec3f up;                           /* 0x8C */
    f32 fade_duration;                  /* 0x98 */
    s32 sfx_index;                      /* 0x9C */
    s32 sfx_handle;                     /* 0xA0 */
    Vec3f offset;                       /* 0xA4 */
    u8 pad_B0[0x04];
    u8 sfx_handle_b;                    /* 0xB4 */
} HangarShip;
typedef struct {
    u8 pad_00[0x10];
    u32 flags;                          /* 0x10 */
    f32 x;                              /* 0x14 */
    f32 y;                              /* 0x18 */
    u8 pad_1C[0x0C];
    ColorRGBA color;                    /* 0x28 */
} HangarSpriteInner;
typedef struct {
    u8 pad_00[0x0C];
    F5_PTR_CELL(HangarSpriteInner) inner; /* 0x0C */
} HangarSprite;
typedef struct {
    u32 flags;
    u32 render_state;
    u32 tex_id;
    s16 idx[4];
    s16 tex_u0, tex_v0;
    s16 tex_u1, tex_v1;
    s16 tex_u2, tex_v2;
    s16 tex_u3, tex_v3;
    ColorRGBA color;
} QuadSub;
typedef struct QuadNode {
    F5_PTR_CELL(struct QuadNode) next;
    F5_PTR_CELL(struct QuadNode) prev;
    F5_PTR_CELL(QuadSub) sub_ptr;
    s32 flags;
    QuadSub sub;
} QuadNode;
typedef struct HangarLineNode {
    F5_PTR_CELL(struct HangarLineNode) next; /* 0x00 */
    u8 pad_04[0x04];
    u32 render_flags;                   /* 0x08 */
    u32 flags;                          /* 0x0C */
    u8 pad_10[0x04];
    ColorRGBA color;                    /* 0x14 */
    u8 pad_18[0x08];
    F5_PTR_CELL(QuadNode) quad_head;    /* 0x20 */
    F5_PTR_CELL(Vec3f) verts_a;         /* 0x24 */
    u8 pad_28[0x1C];
    F5_PTR_CELL(Vec3f) verts_b;         /* 0x44 */
} HangarLineNode;
typedef struct {
    F5_PTR_CELL(HangarLineNode) head;   /* 0x00 */
    f32 mtx[12];                        /* 0x04 */
} HangarCrawlModel;
typedef struct {
    F5_PTR_CELL(void) next;             /* 0x00 */
    s32 flags;                          /* 0x04 */
    s32 aux;                            /* 0x08 */
    F5_PTR_CELL(HangarCrawlModel) data; /* 0x0C */
} HangarCrawlNode;
typedef struct {
    F5_PTR_CELL(void) list;             /* 0x00 */
    s32 aux_head;                       /* 0x04 */
    s32 text_head;                      /* 0x08 */
    u8 pad_0C[0x10];
    f32 fov;                            /* 0x1C */
    f32 aspect;                         /* 0x20 */
} HangarCanvasCtx;
typedef struct {
    u8 spaces[0x40];
    Vec3f verts[512];
} LocalBuf;
typedef struct {
    f32 m[4][3]; /* 0x30 bytes */
} HangarMtx34;
typedef struct {
    u8 raw[0x18];
} HangarSoundDesc;
typedef struct {
    u8 pad[0x1006];
    u8 vol;
} HangarSoundVol;
typedef struct {
    u8 raw[0x94];
} HangarEmitter;
typedef struct {
    u8 pad_00[0x10];
    f32 offset[3];                      /* 0x10 */
    s32 count;                          /* 0x1C */
    u8 pad_20[0x04];
    F5_PTR_CELL(s32) keys;              /* 0x24 */
} HangarPath;
typedef struct {
    u8 pad_00[0x1C];
    F5_PTR_CELL(HangarPath *) paths;    /* 0x1C */
} HangarPathTable;
typedef struct {
    /* 0x00 */ s16 version;
    /* 0x02 */ u16 pad_02;
    /* 0x04 */ u8 flags;
    /* 0x05 */ u8 pad_05[0x3B];
} HangarTexHdr;
typedef struct {
               F5_PTR_CELL(u8) data;
    /* 0x04 */ u8 pad_04[0x20];
               F5_PTR_CELL(u8) header_ptr;
    /* 0x28 */ s16 w;
    /* 0x2A */ s16 h;
    /* 0x2C */ s8 format;
    /* 0x30 */ u32 flags;
    /* 0x34 */ u8 pad_34[0xC];
} HangarTexDesc;

extern s32 g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern F5_PTR_CELL(QuadNode) g_hangar_quad_nodes;
extern u8 g_hangar_studio_input[];
extern HangarEmitter g_hangar_emitters_a[4];
extern HangarShip g_hangar_ships_a[11];
extern Vec3f g_hangar_offset_a;
extern F5_PTR_CELL(u8) g_hangar_model_names_a[11];
extern HangarMtx34 g_hangar_matrix_a;
extern u8 g_hangar_inverse_matrix_a[];
extern u8 g_hangar_listener_cfg_a[];
extern HangarSoundDesc g_env_lighting_state[];
extern f32 g_hangar_camera_t;
extern Vec3f g_hangar_prev_pos;
extern s32 g_hangar_listener_cfg_b;
extern HangarEmitter g_hangar_emitters_b[4];
extern F5_PTR_CELL(HangarPathTable) g_level_data;
extern F5_PTR_CELL(const char) g_hangar_model_names_b[11];
extern F5_PTR_CELL(void) g_hangar_model_paths[11];
extern s32 g_hangar_model_cfg;
extern char g_hangar_name_buf[0xB0];
extern s32 g_data_drive;
extern u8 g_current_level_id;
extern u8 g_hangar_char_map[];
extern F5_PTR_CELL(u16) g_hangar_tile_map;
extern u8 g_hangar_char_widths[];

extern void ui_jukebox_run(s32);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern HangarSprite *backdrop_jpeg_create(const char *, s32, s32, s32, s32, s32);
extern void ui_layer_list_insert_sorted(s32, HangarSpriteInner *, s32);
extern void mem_zero_dcache(void *, s32);
extern s32 save_unlock_flag_get(s32);
extern f32 frame_timer_step_dt(void);
extern void pad_records_pump(void);
extern void pad_button_states_update(void);
extern void dc0_retry_wait(void);
extern void ring_cursor_zeroer(void);
extern s32 ui_layer_list_build_active_chain(s32, s32);
extern void dl_clear_pass_enable_set(s32);
extern void dl_segment_begin(HangarCanvasCtx *);
extern void frame_counter_reset(void);
extern void cast_walk_rec_init_triple(f32 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(f32 *, f32);
extern void rot_matrix_angle_neg_call(f32 *, f32);
extern void rot_matrix_angle_scaled_call(f32 *, f32);
extern void matrix_scale_mul(f32 *, f32, f32, f32);
extern f32 math_ease_in_out_quad(f32);
extern void spline_eval_bspline(void *, Vec3f *, f32);
extern void hob_inst_destroy(HangarModel *);
extern void ui_layer_list_set_visible(s32, HangarSpriteInner *, s32);
extern void dl_color_store_and_coldtbl_gradient_set(s32, s32, s32, f32, f32);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern u32 input_pressed_buttons(s32);
extern void sndVolume(s32, s32, s32);
extern void sndSilence(void);
extern s32 sndIsIdle(void);
extern void save_unlock_flag_set(s32);
extern void ui_screen_end(void);
extern void heap_free(void *);
extern u32 strlen(const char *);
extern void c_memcpy(void *, const void *, s32);
extern void node_pending_pair_clear(void *);
extern void matrix_identity_init(void *);
extern u8 *string_table_get(s32);
extern void sound_bank_init(void);
extern void sndAddStudioInput(s32, void *);
extern void sound_push_song_group(s32);
extern void sound_load_song_data(s32);
extern void sound_song_play(s32, s32);
extern void flyby_sfx_pool_reset(HangarEmitter *);
extern void sound_emitter_start_actor(void *, Vec3f *, Vec3f *, s32);
extern void sndAddListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, f32, f32, s32, s32);
extern void mtx_inverse_3x3(void *, HangarMtx34 *);
extern void sndUpdateListener(void *, F5Vec3fPadded *, F5Vec3fPadded *, F5Vec3fPadded *, F5Vec3fPadded *, s32);
extern s32 sndUpdateEmitter(void *, F5Vec3fPadded *, F5Vec3fPadded *, u8);
extern u8 flyby_sfx_pool_acquire(HangarEmitter *, F5Vec3fPadded *, s32);
extern void flyby_sfx_pool_update(HangarEmitter *, u8, F5Vec3fPadded *);
extern void *memcpy(void *, const void *, u32);
extern void hob_model_load(void *, s32, s32, s32, s32, s32, s32);
extern HangarModel *hob_inst_create(const char *, s32);
extern HangarObjDef *level_obj_find_by_name(const char *);
extern s32 drive_ring_post_open(s32, s32, const char *, s32);
extern void drive_ring_post_close(s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern s32 drive_entry_stored_size(s32, const char *);
extern s32 drive_entry_size_field_select(s32, const char *);
extern void dl_color_bytes_store(s32, s32, s32);
extern void tex_alt_state_flag_set(s32);
extern void render_state_operand_a_select_from_table(s32);
extern u16 tex_desc_relay(HangarTexHdr *, HangarTexDesc *);
extern s32 sprintf(char *, const char *, ...);
extern void level_objects_load(const char *);
extern s32 desc_chunk_list_append();
f32 ui_hangar_text_layout(HangarCrawlModel *root_node);
void ui_hangar_audio_init(void);
void ui_hangar_audio_update(f32 cam_pan_y);
void ui_hangar_models_init(void);
void ui_hangar_fonts_load(void);
f32 *ui_hangar_camera_update(f32 cam_pan_y);
void ui_hangar_list_clear(F5_PTR_CELL(u32) *list_head);
void ui_hangar_list_append(HangarLineNode *list, QuadNode *node);
void ui_hangar_node_append(F5_PTR_CELL(HangarLineNode) *head, HangarLineNode *node);
u8 ui_hangar_char_width(u8 ch);
u16 ui_hangar_char_tile(u8 ch);

extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern u8 g_hangar_color[];
extern u8 g_ui_canvas_ctx[];
extern u8 g_hangar_offset_b[];
extern void *heap_alloc(u32, u16);
extern u8 g_hangar_inverse_matrix_b[];
extern u8 g_hangar_matrix_b[];

static inline void hangar_eval_path(HangarSplineHdr *p, Vec3f *out, f32 t) {
    spline_eval_bspline(p, out, t * ((f32 *)F5_PTR_GET(p->keys, s32))[p->count - 3]);
}

static inline void vec3_cross(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->y * b->z - b->y * a->z;
    dst->y = b->x * a->z - a->x * b->z;
    dst->z = a->x * b->y - b->x * a->y;
}

extern HangarLogoItem g_hangar_logo_items[2];
extern HangarShip g_hangar_ships_b[11];

void ui_hangar_viewer_run(void) {

    HangarCrawlModel crawl;
    HangarCrawlNode crawl_node;
    Vec3f right;
    s32 show_logo;
    s32 exiting;
    s32 can_skip;
    s32 started_ships;
    u32 state;
    s32 logo_fade_frames;
    f32 logo_z;
    f32 fog_near;
    f32 crawl_speed;
    f32 elapsed;
    f32 state4_t;
    f32 end_delay;
    HangarSprite *planet;
    f32 crawl_y;
    f32 fog_far;
    f32 pan_t;
    f32 cam_pan;
    f32 fade;
    f32 crawl_len;
    u32 i;

    ui_jukebox_run(1);
    ui_screen_begin(4, -1, 0, 0, 0, 0, 0, 0, 0, 0);
    ui_hangar_fonts_load();
    planet = backdrop_jpeg_create("planet", 2, 0x40, 0x20, 0, 0);
    F5_PTR_GET(planet->inner, HangarSpriteInner)->x = -320.0f;
    F5_PTR_GET(planet->inner, HangarSpriteInner)->y = 150.0f;
    ui_layer_list_insert_sorted(g_ui_fade_handle, F5_PTR_GET(planet->inner, HangarSpriteInner), 0xA);
    ui_hangar_models_init();
    ui_hangar_audio_init();
    mem_zero_dcache(&crawl_node, 0x10);
    F5_PTR_SET(crawl_node.data, HangarCrawlModel, &crawl);
    crawl_len = ui_hangar_text_layout(&crawl);
    can_skip = save_unlock_flag_get(0x41);
    show_logo = 1;
    crawl_y = -5.0f;
    fog_far = 1.1f;
    fog_near = 15.0f;
    logo_z = 10.6f;
    cam_pan = 0.0f;
    fade = 1.0f;
    end_delay = 0.1f;
    logo_fade_frames = 0;
    started_ships = 0;
    state = 0;
    exiting = 0;
    state4_t = cam_pan;
    elapsed = cam_pan;
    pan_t = 0.0f;
    crawl_speed = (crawl_len / 28.8f) * 1.05f;

    while (1) {
        g_ui_delta_time = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        elapsed += g_ui_delta_time;
        dc0_retry_wait();
        ring_cursor_zeroer();
        F5_PTR_SET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void, NULL);
        ((HangarCanvasCtx *)g_ui_canvas_ctx)->text_head = ui_layer_list_build_active_chain(g_ui_fade_handle, -1);
        ui_hangar_camera_update(cam_pan);
        ui_hangar_audio_update(cam_pan);
        F5_PTR_SET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->next, void, F5_PTR_GET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void));
        F5_PTR_SET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void, &F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->next);
        dl_clear_pass_enable_set(1);
        dl_segment_begin(((HangarCanvasCtx *)g_ui_canvas_ctx));
        frame_counter_reset();
        ((HangarCanvasCtx *)g_ui_canvas_ctx)->text_head = 0;
        F5_PTR_SET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void, NULL);

        switch (state) {
        case HANGAR_CRAWL_INIT:
            cast_walk_rec_init_triple(crawl.mtx, 0.6f, crawl_y, 4.2f);
            sincos_rotate_buffer_scaled(crawl.mtx, -72.0f);
            vec3_add_inplace(crawl.mtx, 0.0f, -0.12f, 0.0f);
            F5_PTR_SET(crawl_node.next, void, F5_PTR_GET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void));
            F5_PTR_SET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void, &crawl_node);
            state = 1;
            /* fallthrough */
        case HANGAR_CRAWL_LOGO_ZOOM:
            logo_z += g_ui_delta_time * 10.0f;
            if (logo_z > 140.0f) {
                fog_near = 15.0f;
                fog_far = 1.5f;
                show_logo = 0;
                state = 2;
            }
            if (logo_z > 90.0f) {
                crawl_y -= (g_ui_delta_time * crawl_speed) / 1.65f;
                goto draw_crawl;
            }
            break;
        case HANGAR_CRAWL_SCROLLING:
            crawl_y -= (g_ui_delta_time * crawl_speed) / 1.65f;
            if (elapsed > 82.5f && (fog_far += g_ui_delta_time * 0.5f, fog_far >= 2.5f)) {
                state = 3;
            } else {
            draw_crawl:
                cast_walk_rec_init_triple(crawl.mtx, 0.2f, crawl_y, 4.2f);
                sincos_rotate_buffer_scaled(crawl.mtx, -72.0f);
                vec3_add_inplace(crawl.mtx, 0.0f, -0.12f, 0.0f);
                F5_PTR_SET(crawl_node.next, void, F5_PTR_GET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void));
                F5_PTR_SET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void, &crawl_node);
            }
            break;
        case HANGAR_CRAWL_PAN_PLANET: {
            f32 py;
            pan_t += g_ui_delta_time * 0.25f;
            if (pan_t > 1.0f) {
                pan_t = 1.0f;
            }
            do {
                cam_pan = math_ease_in_out_quad(pan_t) * 5.0f;
            } while (0);
            {
                f32 thresh = 2.1f;
                py = 150.0f;
                if (cam_pan > thresh) {
                    py -= (((cam_pan - thresh) * 128.0f) / 2.9f);
                }
            }
            F5_PTR_GET(planet->inner, HangarSpriteInner)->y = py;
            if (pan_t == 1.0f) {
                ui_hangar_list_clear(&crawl);
                fog_far = 1.5f;
                state = 4;
                fog_near = 20.0f;
            }
            break;
        }
        case HANGAR_CRAWL_SHIP_FLYBY: {
            state4_t += g_ui_delta_time;
            if (state4_t > 0.3f && started_ships == 0) {
                started_ships = 1;
            }
            for (i = 0; i < 11; i++) {
                HangarModel *m = F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel);
                f32 t = g_hangar_ships_b[i].t + g_ui_delta_time * 0.083333336f;
                f32 sc = F5_PTR_GET(m->hdr, HangarModelHdr)->scale * 0.001f;
                f32 *mtx = m->mtx;
                HangarSplineHdr *p;

                g_hangar_ships_b[i].t = t;
                if (t > 0.8f) {
                    exiting = 1;
                }
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                p = (HangarSplineHdr *)&g_hangar_ships_b[i].path_count;
                hangar_eval_path(p, &g_hangar_ships_b[i].pos, t);
                vec3_cross(&right, &g_hangar_ships_b[i].dir, &g_hangar_ships_b[i].up);
                mem_zero_dcache(mtx, 0x30);
                mtx[2] = g_hangar_ships_b[i].dir.x;
                mtx[5] = g_hangar_ships_b[i].dir.y;
                mtx[8] = g_hangar_ships_b[i].dir.z;
                mtx[0] = g_hangar_ships_b[i].up.x;
                mtx[3] = g_hangar_ships_b[i].up.y;
                mtx[6] = g_hangar_ships_b[i].up.z;
                mtx[1] = right.x;
                mtx[4] = right.y;
                mtx[7] = right.z;
                matrix_scale_mul(mtx, sc, sc, sc);
                vec3_add_inplace(
                    mtx,
                    g_hangar_ships_b[i].pos.x + g_hangar_ships_b[i].offset.x + ((f32 *)g_hangar_offset_b)[0],
                    g_hangar_ships_b[i].pos.y + g_hangar_ships_b[i].offset.y + ((f32 *)g_hangar_offset_b)[1],
                    g_hangar_ships_b[i].pos.z + g_hangar_ships_b[i].offset.z
                );
                F5_PTR_SET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->next, void, F5_PTR_GET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void));
                F5_PTR_SET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void, &F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->next);
            }
            break;
        }
        }

        if (show_logo == 1) {
            HangarLogoItem *logos = g_hangar_logo_items;
            HangarLogoItem *logo = &logos[1];
            f32 *mtx = F5_PTR_GET(logos[1].model, HangarModel)->mtx;
            logo->pos[2] = logo_z;
            matrix_scale_init(mtx, logo->scale[0] * 0.2f, logo->scale[1] * 0.2f, logo->scale[2] * 0.2f);
            sincos_rotate_buffer_scaled(mtx, logo->rot[0]);
            rot_matrix_angle_neg_call(mtx, logo->rot[1]);
            rot_matrix_angle_scaled_call(mtx, logo->rot[2]);
            vec3_add_inplace(mtx, logo->pos[0], logo->pos[1], logo->pos[2] * 0.2f);
            F5_PTR_SET(F5_PTR_GET(logos[1].model, HangarModel)->next, void, F5_PTR_GET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void));
            F5_PTR_SET(((HangarCanvasCtx *)g_ui_canvas_ctx)->list, void, &F5_PTR_GET(logos[1].model, HangarModel)->next);
        } else {
            logo_fade_frames++;
            if (logo_fade_frames == 4) {
                hob_inst_destroy(F5_PTR_GET(g_hangar_logo_items[1].model, HangarModel));
                F5_PTR_SET(g_hangar_logo_items[1].model, HangarModel, NULL);
            }
            if (logo_fade_frames == 8) {
                ui_layer_list_set_visible(g_ui_fade_handle, F5_PTR_GET(planet->inner, HangarSpriteInner), 1);
            }
        }

        dl_color_store_and_coldtbl_gradient_set(0, 0, 0, fog_near, fog_far);
        dl_clear_pass_enable_set(0);
        dl_segment_begin(((HangarCanvasCtx *)g_ui_canvas_ctx));
        dl_frame_seal();
        frame_post_seal_gc(0xFF);

        if (can_skip != 0) {
            if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
                exiting = 1;
            }
        }
        if (exiting != 0) {
            u8 c;
            HangarLineNode *ln;

            if (fade == 1.0f) {
                sndVolume(0, 0x5DC, 0xFD);
                sndVolume(0, 0x5DC, 0xFE);
            }
            fade -= g_ui_delta_time;
            if (fade < 0.0f) {
                fade = 0.0f;
                end_delay -= g_ui_delta_time;
                if (end_delay < 0.0f) {
                    break;
                }
            }
            c = (u32)(fade * 255.0f);
            F5_PTR_GET(planet->inner, HangarSpriteInner)->flags |= 2;
            F5_PTR_GET(planet->inner, HangarSpriteInner)->color.r = c;
            F5_PTR_GET(planet->inner, HangarSpriteInner)->color.g = c;
            F5_PTR_GET(planet->inner, HangarSpriteInner)->color.b = c;
            F5_PTR_GET(planet->inner, HangarSpriteInner)->color.a = 0xFF;
            if (F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel) != NULL) {
                F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.r = c;
                F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.g = c;
                F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.b = c;
                F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.a = 0xFF;
            }
            if (F5_PTR_GET(g_hangar_logo_items[1].model, HangarModel) != NULL) {
                F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[1].model, HangarModel)->mat, HangarMat)->color.r = (u32)(fade * (f32)((ColorRGBA *)g_hangar_color)->r);
                F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[1].model, HangarModel)->mat, HangarMat)->color.g = (u32)(fade * (f32)((ColorRGBA *)g_hangar_color)->g);
                F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[1].model, HangarModel)->mat, HangarMat)->color.b = (u32)(fade * (f32)((ColorRGBA *)g_hangar_color)->b);
            }
            for (ln = F5_PTR_GET(crawl.head, HangarLineNode); ln != NULL; ln = F5_PTR_GET(ln->next, struct HangarLineNode)) {
                ln->color.r = (u32)(fade * (f32)((ColorRGBA *)g_hangar_color)->r);
                ln->color.g = (u32)(fade * (f32)((ColorRGBA *)g_hangar_color)->g);
                ln->color.b = (u32)(fade * (f32)((ColorRGBA *)g_hangar_color)->b);
            }
            for (i = 0; i < 11; i++) {
                F5_PTR_GET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->mat, HangarMat)->color.r = c;
                F5_PTR_GET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->mat, HangarMat)->color.g = c;
                F5_PTR_GET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->mat, HangarMat)->color.b = c;
                F5_PTR_GET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->mat, HangarMat)->color.a = 0xFF;
            }
        }
    }

    sndSilence();
    while (sndIsIdle() == 0) {
    }
    save_unlock_flag_set(0x41);
    ui_screen_end();
}

f32 ui_hangar_text_layout(HangarCrawlModel *root_node) {

    LocalBuf local;
    u8 *str;
    u8 *p;
    u8 *wrap_limit;
    u16 nchars;
    u16 i;
    s32 quad_idx;
    f32 y;
    u8 ch;

    str = string_table_get(0x32);
    nchars = 0;
    for (i = 0; i < strlen((const char *)str); i++) {
        u8 c = str[i];
        if (c != '\n' && c != '*') {
            nchars++;
        }
    }

    F5_PTR_SET(g_hangar_quad_nodes, QuadNode, heap_alloc(nchars * sizeof(QuadNode), 0));
    p = str;
    wrap_limit = NULL;
    quad_idx = 0;
    y = 0.0f;
    mem_zero_dcache(root_node, sizeof(HangarCrawlModel));

    do {
        HangarLineNode *line = heap_alloc(sizeof(HangarLineNode), 0);
        u8 nspaces;
        u32 nverts;
        f32 x;
        f32 sx;
        f32 sy;
        s32 centered;
        u8 *line_start;
        s32 line_quad_start;

    retry_line:
        F5_PTR_SET(line->verts_b, Vec3f, NULL);
        mem_zero_dcache(line, 0x44);
        line->render_flags = 0x160009;
        nspaces = 0;
        nverts = 0;
        x = 0.0f;
        sx = 1.0f;
        centered = 0;
        line_start = p;
        line_quad_start = quad_idx;
        line->flags = 1;
        line->color = (*(ColorRGBA *)g_hangar_color);
        sy = 1.0f;

        while (1) {
            ch = *p++;
            if (ch == '\n' || ch == '\0' || wrap_limit == p || (x > 7.7f && ch == ' ')) {
                wrap_limit = NULL;
                if (nverts != 0) {
                    s32 bytes = nverts * sizeof(Vec3f);
                    Vec3f *buf = heap_alloc(bytes, 0);
                    F5_PTR_SET(line->verts_a, Vec3f, buf);
                    F5_PTR_SET(line->verts_b, Vec3f, buf);
                    c_memcpy(buf, local.verts, bytes);
                }
                node_pending_pair_clear(line);

                if (nverts != 0) {
                    f32 width = F5_PTR_GET(line->verts_b, Vec3f)[nverts - 4].x + (f32)ui_hangar_char_width(0) * 0.015625f * sx;
                    if (centered != 0) {
                        f32 off = (8.7f - width) * 0.5f;
                        for (i = 0; i < nverts; i++) {
                            F5_PTR_GET(line->verts_b, Vec3f)[i].x += off;
                        }
                    } else {
                        f32 gap = (8.7f - width) / (f32)nspaces;
                        if (gap < -0.1f) {
                            wrap_limit = p - 2;
                            heap_free(F5_PTR_GET(line->verts_b, Vec3f));
                            while (*wrap_limit != ' ') {
                                wrap_limit--;
                            }
                            wrap_limit++;
                            p = line_start;
                            quad_idx = line_quad_start;
                            goto retry_line;
                        }
                        if (ch != '\n' && ch != '\0') {
                            for (i = 0; i < nspaces; i++) {
                                u16 k;
                                for (k = local.spaces[i]; k < nverts; k++) {
                                    F5_PTR_GET(line->verts_b, Vec3f)[k].x += gap;
                                }
                            }
                        }
                    }
                    for (i = 0; i < nverts; i++) {
                        F5_PTR_GET(line->verts_b, Vec3f)[i].x -= 4.35f;
                    }
                }
                ui_hangar_node_append(&root_node->head, line);
                y += 1.2f;
                break;
            }
            switch (ch) {
                case ' ':
                    local.spaces[nspaces++] = nverts;
                    x += 0.28f;
                    break;
                case '*':
                    centered = 1;
                    break;
                case '{':
                    sx = 1.2f;
                    sy = 1.8f;
                    x = 0.100000024f;
                    break;
                case '}':
                    sx = 0.86956525f;
                    sy = 0.7692308f;
                    x = -0.065217376f;
                    break;
                default: {
                    s32 tex = (s32)F5_PACK_MAT_ONLY(ui_hangar_char_tile(ch));
                    u8 *base_v = (u8 *)&local + nverts * sizeof(Vec3f);
                    QuadNode *q = (QuadNode *)(quad_idx * sizeof(QuadNode) + (u32)F5_PTR_GET(g_hangar_quad_nodes, QuadNode));
                    QuadSub *sub = &q->sub;
                    u16 base = nverts;
                    u32 row, col;
                    Vec3f *v;
                    s32 k;
                    base_v += 0x40;
                    F5_PTR_SET(q->prev, struct QuadNode, NULL);
                    F5_PTR_SET(q->next, struct QuadNode, NULL);
                    F5_PTR_SET(q->sub_ptr, QuadSub, sub);
                    q->flags = 1;
                    q->sub.flags = 0xC;
                    sub->render_state = 0x0A0C9005;
                    sub->tex_id = 0;
                    sub->idx[0] = base;
                    sub->idx[1] = base + 1;
                    sub->idx[2] = base + 3;
                    sub->idx[3] = base + 2;
                    sub->tex_u0 = sub->tex_v0 = sub->tex_v1 = sub->tex_u3 = 0;
                    sub->tex_u1 = sub->tex_u2 = sub->tex_v2 = sub->tex_v3 = 0xFC0;
                    q->sub.flags |= 0x82;
                    sub->tex_id = tex;
                    sub->color.r = 0xFF;
                    sub->color.g = 0xFF;
                    sub->color.b = 0xFF;
                    sub->color.a = 0xFF;

                    k = 0;
                    for (row = 0; row < 2; row++) {
                        for (col = 0; col < 2; col++) {
                            v = &((Vec3f *)base_v)[k];
                            v->x = sx * ((f32)col + -0.5f) + x;
                            v->y = sy * ((f32)row + -0.5f) + y;
                            v->z = 0.0f;
                            k++;
                        }
                    }
                    nverts += 4;
                    ui_hangar_list_append(line, &F5_PTR_GET(g_hangar_quad_nodes, QuadNode)[quad_idx]);
                    quad_idx++;
                    x += (f32)ui_hangar_char_width(ch) * 0.015625f * sx;
                    break;
                }
            }
        }
    } while (ch != '\0');

    matrix_identity_init(root_node->mtx);
    return y;
}

static __inline__ void vec3_add3(Vec3f *dst, Vec3f *a, Vec3f *b, Vec3f *c) {
    dst->x = a->x + b->x + c->x;
    dst->y = a->y + b->y + c->y;
    dst->z = a->z + b->z + c->z;
}

static __inline__ void vec3_norm(Vec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ void mtx_scale_2(HangarMtx34 *m, f32 s, f32 sz) {

    matrix_scale_init(m, s, s, sz);
}

static __inline__ void mtx_trans_all(HangarMtx34 *m, f32 v) {

    vec3_add_inplace(m, v, v, v);
}

void ui_hangar_audio_init(void) {

    u8 i;
    Vec3f pos;
    Vec3f vel;
    Vec3f cam_pos;
    Vec3f cam_fwd;
    Vec3f cam_up;

    sound_bank_init();
    sndAddStudioInput(0, g_hangar_studio_input);
    sound_push_song_group(0);
    sound_load_song_data(0);
    sound_song_play(0, 0);
    sndVolume(0x7F, 0, 0xFD);
    sndVolume(0x6E, 0x1F4, 0xFE);

    for (i = 0; i < 4; i++) {
        flyby_sfx_pool_reset(&g_hangar_emitters_a[i]);
    }

    for (i = 0; i < 11; i++) {
        void *sub = &g_hangar_ships_a[i].path_count;
        Vec3f *p = &g_hangar_ships_a[i].pos;
        spline_eval_bspline(sub, p, 0.0f);
        vec3_add3(&pos, p, &g_hangar_ships_a[i].offset, &g_hangar_offset_a);
        g_hangar_ships_a[i].sfx_handle_b = 0xFF;
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        switch (F5_PTR_GET(g_hangar_model_names_a[i], u8)[0]) {
            case 'd':
                sound_emitter_start_actor(g_hangar_ships_a[i].emitter, &pos, &vel, 0x2A);
                break;
            case 'l':
                sound_emitter_start_actor(g_hangar_ships_a[i].emitter, &pos, &vel, 0x2B);
                break;
        }
    }

    mtx_scale_2(&g_hangar_matrix_a, 0.625f, 1.0f);
    mtx_trans_all(&g_hangar_matrix_a, 0.0f);
    mtx_inverse_3x3(g_hangar_inverse_matrix_a, &g_hangar_matrix_a);

    cam_pos.x = g_hangar_matrix_a.m[3][0];
    cam_pos.y = g_hangar_matrix_a.m[3][1];
    cam_pos.z = g_hangar_matrix_a.m[3][2];

    cam_fwd.x = g_hangar_matrix_a.m[0][2];
    cam_fwd.y = g_hangar_matrix_a.m[1][2];
    cam_fwd.z = g_hangar_matrix_a.m[2][2];
    vec3_norm(&cam_fwd);

    cam_up.x = -g_hangar_matrix_a.m[0][1];
    cam_up.y = -g_hangar_matrix_a.m[1][1];
    cam_up.z = -g_hangar_matrix_a.m[2][1];
    vec3_norm(&cam_up);

    sndAddListener(g_hangar_listener_cfg_a, &cam_pos, &cam_fwd, &cam_fwd, &cam_up, 170.0f, 170.0f, 1400.0f, 0, 0x7F);
}

static inline void vec3_add3_u2(Vec3f *out, Vec3f *a, Vec3f *b, Vec3f *c) {
    out->x = a->x + b->x + c->x;
    out->y = a->y + b->y + c->y;
    out->z = a->z + b->z + c->z;
}

static __inline__ f32 get_speed(HangarSplineHdr *sub) {
    return ((f32 *)F5_PTR_GET(sub->keys, s32))[sub->count - 3] * (1.0f / 12.0f);
}

static inline void vec3_scale(Vec3f *out, Vec3f *v, f32 s) {
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void mtx_scale_2_u2(HangarMtx34 *m, f32 s, f32 sz) {

    matrix_scale_init(m, s, s, sz);
}

static __inline__ void mtx_trans_xz(HangarMtx34 *m, f32 xz, f32 y) {

    vec3_add_inplace(m, xz, y, xz);
}

static __inline__ HangarMtx34 *mtx_setup(f32 cam_pan_y) {

    mtx_scale_2_u2(((HangarMtx34 *)g_hangar_matrix_b), 0.625f, 1.0f);
    mtx_trans_xz(((HangarMtx34 *)g_hangar_matrix_b), 0.0f, cam_pan_y);
    mtx_inverse_3x3(((s32 *)g_hangar_inverse_matrix_b), ((HangarMtx34 *)g_hangar_matrix_b));
    return ((HangarMtx34 *)g_hangar_matrix_b);
}

void ui_hangar_audio_update(f32 cam_pan_y) {

    F5Vec3fPadded pos;
    F5Vec3fPadded fwd;
    F5Vec3fPadded up;
    F5Vec3fPadded vel;
    F5Vec3fPadded src_pos;
    F5Vec3fPadded src_vel;
    HangarMtx34 *m;
    u16 i;

    g_hangar_camera_t = (cam_pan_y != 0.0f) ? (g_hangar_camera_t + g_ui_delta_time / 5.0f) : 0.0f;
    if (g_hangar_camera_t >= 1.0f) {
        g_hangar_camera_t = 1.0f;
    }

    m = mtx_setup(cam_pan_y);

    pos.x = m->m[3][0];
    pos.y = m->m[3][1];
    pos.z = m->m[3][2];

    if (g_ui_delta_time > 0.0f) {
        vel.x = (pos.x - g_hangar_prev_pos.x) / g_ui_delta_time;
        vel.y = (pos.y - g_hangar_prev_pos.y) / g_ui_delta_time;
        vel.z = (pos.z - g_hangar_prev_pos.z) / g_ui_delta_time;
    } else {
        vel.z = 0.0f;
        vel.y = 0.0f;
        vel.x = 0.0f;
    }

    g_hangar_prev_pos = *(Vec3f *)&pos;

    fwd.x = m->m[0][2];
    fwd.y = m->m[1][2];
    fwd.z = m->m[2][2];

    up.x = -m->m[0][1];
    up.y = -m->m[1][1];
    up.z = -m->m[2][1];

    sndUpdateListener(&g_hangar_listener_cfg_b, &pos, &vel, &fwd, &up, 0x7F);

    for (i = 0; i < 11; i++) {
        f32 spd;
        s32 snd_idx;

        vec3_add3_u2((Vec3f *)&src_pos, &g_hangar_ships_b[i].pos, &g_hangar_ships_b[i].offset, ((Vec3f *)g_hangar_offset_b));

        spd = get_speed((HangarSplineHdr *)&g_hangar_ships_b[i].path_count);
        vec3_scale((Vec3f *)&src_vel, &g_hangar_ships_b[i].vel_dir, spd);


        if (g_hangar_ships_b[i].t > 0.0f) {
            if (g_hangar_ships_b[i].volume_t < 1.0f) {
                g_hangar_ships_b[i].volume_t += g_ui_delta_time;
                if (g_hangar_ships_b[i].volume_t >= 1.0f) {
                    g_hangar_ships_b[i].volume_t = 1.0f;
                    if (i != 10) {
                        g_hangar_ships_b[i].sfx_handle_b = flyby_sfx_pool_acquire(&g_hangar_emitters_b[(u16)(i & 3)], &src_pos, 0x1C);
                    }
                }
            }
        }

        if (i == 10) {
            snd_idx = 0x2B;
        } else {
            snd_idx = 0x2A;
        }
        sndUpdateEmitter(
            g_hangar_ships_b[i].emitter,
            &src_pos,
            &src_vel,
            (u8)(((HangarSoundVol *)&g_env_lighting_state[snd_idx])->vol * g_hangar_ships_b[i].volume_t)
        );
        flyby_sfx_pool_update(&g_hangar_emitters_b[(u16)(i & 3)], g_hangar_ships_b[i].sfx_handle_b, &src_pos);
    }
}

static inline void vec3_scale_u3(f32 *dst, const f32 *src, f32 s) {
    dst[0] = s * src[0];
    dst[1] = s * src[1];
    dst[2] = s * src[2];
}

void ui_hangar_models_init(void) {

    u16 i;

    F5_PTR_SET(g_hangar_logo_items[0].name, const u8, (const u8 *)"+starwars");
    F5_PTR_SET(g_hangar_logo_items[1].name, const u8, (const u8 *)"-starwars_logo");

    for (i = 0; i < 2; i++) {
        HangarLogoItem *item;
        const u8 *name = F5_PTR_GET(g_hangar_logo_items[i].name, const u8);
        s32 len = 0;
        HangarModel *model;
        HangarObjDef *def;

        if (name[1] != '\0' && name[1] != '#' && name[1] != '*') {
            do {
                g_hangar_name_buf[len] = name[len + 1];
                len++;
            } while (name[len + 1] != '\0' && name[len + 1] != '#' && name[len + 1] != '*');
        }
        g_hangar_name_buf[len] = '\0';

        F5_PTR_SET(g_hangar_logo_items[i].model, HangarModel, hob_inst_create(g_hangar_name_buf, 0));
        item = &g_hangar_logo_items[i];
        def = level_obj_find_by_name((const char *)(F5_PTR_GET(item->name, const u8) + 1));
        F5_PTR_SET(g_hangar_logo_items[i].def, HangarObjDef, def);
        memcpy(g_hangar_logo_items[i].pos, def->pos, 12);
        memcpy(g_hangar_logo_items[i].rot, def->rot, 12);

        model = F5_PTR_GET(g_hangar_logo_items[i].model, HangarModel);
        vec3_scale_u3(g_hangar_logo_items[i].scale, def->scale, F5_PTR_GET(model->hdr, HangarModelHdr)->scale);

        matrix_scale_init(model->mtx, item->scale[0], item->scale[1], item->scale[2]);
        sincos_rotate_buffer_scaled(model->mtx, item->rot[0]);
        rot_matrix_angle_neg_call(model->mtx, item->rot[1]);
        rot_matrix_angle_scaled_call(model->mtx, item->rot[2]);
        vec3_add_inplace(model->mtx, item->pos[0], item->pos[1], item->pos[2]);
    }

    F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->flags |= 1;
    F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[1].model, HangarModel)->mat, HangarMat)->flags |= 1;
    F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.r = 0xFF;
    F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.g = 0xFF;
    F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.b = 0xFF;
    F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[0].model, HangarModel)->mat, HangarMat)->color.a = 0xFF;
    F5_PTR_GET(F5_PTR_GET(g_hangar_logo_items[1].model, HangarModel)->mat, HangarMat)->color = (*(ColorRGBA *)g_hangar_color);

    for (i = 0; i < 11 && F5_PTR_GET(g_hangar_model_paths[i], void) != NULL; i++) {
        hob_model_load(F5_PTR_GET(g_hangar_model_paths[i], void), 0, 1, 0x10000, 0, 0, 0);
    }

    for (i = 0; i < 11; i++) {
        HangarModel *model;
        HangarPath *path;

        g_hangar_ships_b[i].t = (f32)i * -0.03f;
        g_hangar_ships_b[i].volume_t = 0.0f;

        model = hob_inst_create(F5_PTR_GET(g_hangar_model_names_b[i], const char), 0);
        F5_PTR_SET(g_hangar_ships_b[i].model, HangarModel, model);
        F5_PTR_SET(model->def, void, &g_hangar_model_cfg);
        F5_PTR_GET(model->mat, HangarMat)->flags |= 1;
        F5_PTR_GET(model->mat, HangarMat)->color.r = 0xFF;
        F5_PTR_GET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->mat, HangarMat)->color.g = 0xFF;
        F5_PTR_GET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->mat, HangarMat)->color.b = 0xFF;
        F5_PTR_GET(F5_PTR_GET(g_hangar_ships_b[i].model, HangarModel)->mat, HangarMat)->color.a = 0xFF;

        path = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_level_data, HangarPathTable)->paths, HangarPath *), i, HangarPath);
        g_hangar_ships_b[i].path_count = path->count;
        F5_PTR_SET(g_hangar_ships_b[i].path_keys, s32, F5_PTR_GET(path->keys, s32));
        g_hangar_ships_b[i].path_end = F5_PTR_GET(path->keys, s32)[path->count - 2];
        memcpy(&g_hangar_ships_b[i].offset, path->offset, 12);
        g_hangar_ships_b[i].fade_duration = 2.0f;
        g_hangar_ships_b[i].sfx_index = 0;
        g_hangar_ships_b[i].sfx_handle = -1;
    }

    g_hangar_ships_b[10].fade_duration = 0.0f;
}

void ui_hangar_fonts_load(void) {

    char path[64];
    HangarTexHdr hdr;
    HangarTexDesc desc;
    s32 size;
    u8 *buf;
    u8 *ptr;
    s32 fd;
    u32 i;

    ((HangarCanvasCtx *)g_ui_canvas_ctx)->fov = 0.1171875f;
    ((HangarCanvasCtx *)g_ui_canvas_ctx)->aspect = 78.125f;
    render_state_operand_a_select_from_table(0);
    dl_color_bytes_store(0, 0, 0);
    tex_alt_state_flag_set(1);
    g_current_level_id = LEVEL_FRONTEND_HANGAR;
    level_objects_load("frontend/starwars");
    sprintf(path, "fonts/starwars50");
    size = drive_entry_stored_size(g_data_drive, path);
    F5_PTR_SET(g_hangar_tile_map, u16, heap_alloc(0xCA, 0));
    buf = heap_alloc(size, 0);
    size = drive_entry_size_field_select(g_data_drive, path);
    fd = drive_ring_post_open(0, g_data_drive, path, 0);
    drive_ring_post_read(0, fd, 0, size, buf);
    drive_ring_post_close(fd);
    mem_zero_dcache(&hdr, 0x14);
    hdr.version = 1;
    mem_zero_dcache(&desc, 0x38);
    desc.flags = 0x20000104;
    F5_PTR_SET(desc.header_ptr, u8, &hdr.flags);
    desc.w = 0x40;
    desc.h = 0x40;
    desc.format = 1;
    ptr = buf + 0x10;
    for (i = 0; i < 0x65; i++) {
        F5_PTR_SET(desc.data, u8, ptr + i * 0x800);
        hdr.flags = g_hangar_char_map[i];
        F5_PTR_GET(g_hangar_tile_map, u16)[i] = tex_desc_relay(&hdr, &desc);
    }
    heap_free(buf);
}

f32 *ui_hangar_camera_update(f32 cam_pan_y) {

    matrix_scale_init(((f32 *)g_hangar_matrix_b), 0.625f, 0.625f, 1.0f);
    vec3_add_inplace(((f32 *)g_hangar_matrix_b), 0.0f, cam_pan_y, 0.0f);
    mtx_inverse_3x3(((f32 *)g_hangar_inverse_matrix_b), ((f32 *)g_hangar_matrix_b));
    return ((f32 *)g_hangar_matrix_b);
}

void ui_hangar_list_clear(F5_PTR_CELL(u32) *list_head) {
    u32 *descItemPtr;

    descItemPtr = F5_PTR_GET(*list_head, u32);
    if (descItemPtr != NULL) {
        do {
            desc_chunk_list_append(descItemPtr);
            descItemPtr = F5_PTR_LOAD(descItemPtr, u32);
        } while (descItemPtr != NULL);
    }
}

void ui_hangar_list_append(HangarLineNode *list, QuadNode *node) {
    QuadNode *cur;

    if (F5_PTR_GET(list->quad_head, QuadNode) == NULL) {
        F5_PTR_SET(list->quad_head, QuadNode, node);
        return;
    }
    for (cur = F5_PTR_GET(list->quad_head, QuadNode); F5_PTR_GET(cur->next, struct QuadNode) != NULL; cur = F5_PTR_GET(cur->next, struct QuadNode)) {
    }
    F5_PTR_SET(cur->next, struct QuadNode, node);
    F5_PTR_SET(node->prev, struct QuadNode, cur);
}

void ui_hangar_node_append(F5_PTR_CELL(HangarLineNode) *head, HangarLineNode *node) {
    HangarLineNode *cur;

    if (F5_PTR_GET(*head, HangarLineNode) == NULL) {
        F5_PTR_SET(*head, HangarLineNode, node);
        return;
    }
    for (cur = F5_PTR_GET(*head, HangarLineNode); F5_PTR_GET(cur->next, struct HangarLineNode) != NULL; cur = F5_PTR_GET(cur->next, struct HangarLineNode)) {
    }
    F5_PTR_SET(cur->next, struct HangarLineNode, node);
}

u8 ui_hangar_char_width(u8 ch) {
    u32 i;

    for (i = 0; i < 0x65; i++) {
        if (g_hangar_char_map[i] == ch) {
            return g_hangar_char_widths[i];
        }
    }
    return 0;
}

u16 ui_hangar_char_tile(u8 ch) {
    u32 i;

    for (i = 0; i < 0x65; i++) {
        if (g_hangar_char_map[i] == ch) {
            return F5_PTR_GET(g_hangar_tile_map, u16)[i];
        }
    }
    return 0xFFFF;
}
