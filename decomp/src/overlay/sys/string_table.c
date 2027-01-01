/* Merged Pure-C TU: overlay/sys/string_table (3 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_funcs.h"

extern u8 *heap_alloc(s32, s32);
extern void drive_ring_post_close(s32);
extern void heap_free(void *);
extern s32 g_data_drive;
extern u8 g_game_ctx;
extern u16 g_string_table_count;
extern s32 k_str_null;

extern s32 drive_ring_post_open(F5_RET_ABI(void *, s32), s32, F5_RET_ABI(u32, s32), F5_RET_ABI(u16, s32));
extern void drive_ring_post_read(s32, s32, s32, s32, void *);

extern struct {
    u16 lang_count;
    u16 string_count;
    s32 lang_offsets[6];
} g_string_table_hdr;

extern F5_PTR_CELL(void) g_string_table_buf;

void string_table_load(s32 name) {

    s32 fd;
    s32 rem;
    u32 key;
    u8 *p;
    u32 b;

    fd = drive_ring_post_open(0, g_data_drive, name, 1);
    drive_ring_post_read(0, fd, 0, 0x1C, &g_string_table_hdr);
    g_string_table_count = g_string_table_hdr.string_count;
    if (g_game_ctx >= g_string_table_hdr.lang_count) {
        g_game_ctx = 0;
    }
    rem = g_string_table_hdr.lang_offsets[g_game_ctx + 1] - g_string_table_hdr.lang_offsets[g_game_ctx];
    F5_PTR_SET(g_string_table_buf, void, heap_alloc(rem, 0));
    drive_ring_post_read(0, fd, g_string_table_hdr.lang_offsets[g_game_ctx], rem, F5_PTR_GET(g_string_table_buf, u8));
    drive_ring_post_close(fd);
    key = 0xF5;
    p = F5_PTR_GET(g_string_table_buf, u8) + (g_string_table_count * 2);
    rem = rem - (g_string_table_count * 2);
    while (rem != 0) {
        rem--;
        b = key ^ *p;
        key ^= b;
        *p++ = b;
    }
}

s32 *string_table_get(s32 idx) {

    if ((idx >= 0) && (idx < (s32) g_string_table_count)) {
        return (s32 *)(F5_PTR_GET(g_string_table_buf, u8) + F5_PTR_GET(g_string_table_buf, u16)[idx]);
    }
    return &k_str_null;
}

void string_table_free(void) {

    if (F5_PTR_GET(g_string_table_buf, void) != NULL) {
        heap_free(F5_PTR_GET(g_string_table_buf, void));
    }
    F5_PTR_SET(g_string_table_buf, void, NULL);
}
