/* MATCHING TIER-1 (m2c batch gcc2951_w32_o2_4300_asn64): res_load_by_name @ 0x4105f8b0 (156 B) */
#include "types.h"

extern F5_RET_ABI(void *, u32) heap_alloc();
extern s32 drive_ring_post_open();
extern s32 drive_ring_post_close();
extern F5_RET_ABI(u8, s32) drive_ring_post_read(void *, s32, s32, s32, void *);
extern s32 drive_entry_stored_size();
extern s32 g_data_drive;
F5_RET_ABI(void *, u32) asset_load_file(u32 file_path, u16 alloc_flags) {
    u32 buf;
    s32 size;
    s32 fd;

    size = drive_entry_stored_size(g_data_drive, file_path);
    buf = (u32)(unsigned long)heap_alloc(size, alloc_flags);
    fd = drive_ring_post_open(0, g_data_drive, file_path, 0);
    drive_ring_post_read(0, fd, 0, size, F5_PTR(void, buf));
    drive_ring_post_close(fd);
    return F5_RET_ABI(F5_PTR(void, buf), buf);
}
