/* Merged Pure-C TU: overlay/fx/tex_loader (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "f5_shared_types.h"

typedef struct {
    u32 ptrs[8];
    u32 palette;
    F5_PTR_CELL(char) name;
    s16 width;
    s16 height;
    u32 mips;
    u32 flags;
} TexPackHdr;
typedef struct {
    u32 size;
    TexPackHdr hdr;
} TexPackFile;
typedef struct {
    u16 entry_flags;
    u16 pad2;
    char name[0x3C];
} TexPackDesc;
typedef struct {
    u32 ptrs[8];
    u32 palette;
    F5_PTR_CELL(char) name;
    s16 width;
    s16 height;
    u32 mips;
    u32 flags;
} TexStripHdr;
typedef struct {
    u32 entry_flags;
    TexStripHdr hdr;
} TexStripFile;
typedef struct {
    u16 entry_flags;
    u16 pad2;
    char name[0x3C];
} TexStripDesc;
typedef struct {
    u32 flags;
    u32 aux_ptrs;
    u16 width;
    u16 height;
    u8 r;
    u8 g;
    u8 b;
    u8 padF;
} TexRmFileHdr;
typedef struct {
    F5_PTR_CELL(void) data;
    u32 aux_ptrs[7];
    F5_PTR_CELL(void) pal;
    F5_PTR_CELL(char) name;
    u16 width;
    u16 height;
    u8 mips;
    u8 pad2D[3];
    u32 flags;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} TexRmHdr;
typedef struct {
    u8 data[0x40];
} TexRmDesc;
typedef struct {
    u32 ptrs[8];
    u32 palette;
    u32 name_ptr;
    u32 dims_packed;
    u32 mips;
    u32 flags;
} TexSingleHdr;
typedef struct {
    u32 entry_flags;
    TexSingleHdr hdr;
} TexSingleFile;
typedef struct {
    u16 entry_flags;
    u16 pad2;
    char name[0x3C];
} TexSingleDesc;
typedef struct {
    s32 ptrs[8];
    s32 palette;
    s32 name;
} TexRelocHdr;

extern F5_PTR_CELL(void) g_data_drive;
extern u16 g_tex_rm_counter;

extern u32 drive_entry_size_field_select(void *, const char *);
extern s32 drive_ring_post_open(s32, void *, const char *, s32);
extern void drive_ring_post_close(s32);
extern s32 sprintf(char *, const char *, ...);
extern void heap_free(void *);
extern void name_table_entry_walk(char *, char *);
extern void mem_zero_dcache(void *, s32);

extern s32 drive_entry_stored_size(s32, void *);
extern void *heap_alloc(u32, u16);
extern u8 drive_ring_post_read(void *, s32, s32, s32, void *);
extern void *record_name_field_copy(void *, void *, s32);
extern s32 tex_desc_relay(s32, s32);
extern u32 asset_load_file(s32, u16);

static inline void relocate_tex_hdr(TexPackHdr *hdr) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (hdr->ptrs[i] != 0) {
            hdr->ptrs[i] += (u32)hdr;
        }
    }
    if (hdr->palette != 0) {
        hdr->palette += (u32)hdr;
    }
    if (F5_PTR_GET(hdr->name, char) != NULL) {
        F5_PTR_SET(hdr->name, char, (char *)((u32)F5_PTR_GET(hdr->name, char) + (u32)hdr));
    }
}

u16 *tex_load_pack(const char *pack_path, const char *name_prefix, u16 *out_ids, u32 extra_flags, s32 frame_stride) {

    TexPackDesc desc;
    u32 size;
    s32 fd;
    u8 *buf;
    TexPackFile *cur;
    u32 off;
    s32 count;
    s32 i;
    u16 *out;

    size = drive_entry_stored_size(F5_PTR_GET(g_data_drive, void), pack_path);
    buf = heap_alloc(size, 4);
    if (buf == NULL) {
        buf = heap_alloc(size, 0);
    }

    size = drive_entry_size_field_select(F5_PTR_GET(g_data_drive, void), pack_path);
    fd = drive_ring_post_open(0, F5_PTR_GET(g_data_drive, void), pack_path, 0);
    drive_ring_post_read(0, fd, 0, size, buf);
    drive_ring_post_close(fd);

    cur = (TexPackFile *)buf;
    off = 0;
    count = 0;
    while (off < size - 0x10) {
        count++;
        off += (cur->size + 7) & ~3;
        cur = (TexPackFile *)(buf + off);
    }

    out = out_ids;
    if (out == NULL) {
        out = heap_alloc((count + 1) * 2, 0);
    }

    desc.entry_flags = 1;
    cur = (TexPackFile *)buf;
    off = 0;
    for (i = 0; i < count; i++) {
        relocate_tex_hdr(&cur->hdr);
        if (frame_stride == 0 || (i % frame_stride) == 0) {
            cur->hdr.flags |= extra_flags;
            if (name_prefix != NULL) {
                sprintf(desc.name, "%s%d", name_prefix, i);
                F5_PTR_SET(cur->hdr.name, char, desc.name);
            } else {
                record_name_field_copy(desc.name, F5_PTR_GET(cur->hdr.name, char), 0x10);
            }
            out[i] = tex_desc_relay(&desc, &cur->hdr);
        } else {
            out[i] = out[i - (i % frame_stride)];
        }
        off += (cur->size + 7) & ~3;
        cur = (TexPackFile *)(buf + off);
    }

    if (out_ids == NULL) {
        out[i] = 0xFFFF;
    }

    heap_free(buf);
    return out;
}

static inline void relocate_tex_hdr_u1(TexStripHdr *hdr) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (hdr->ptrs[i] != 0) {
            hdr->ptrs[i] += (u32)hdr;
        }
    }
    if (hdr->palette != 0) {
        hdr->palette += (u32)hdr;
    }
    if (F5_PTR_GET(hdr->name, char) != NULL) {
        F5_PTR_SET(hdr->name, char, (char *)((u32)F5_PTR_GET(hdr->name, char) + (u32)hdr));
    }
}

void tex_load_strip_frames(const char *strip_path, const char *name_prefix, u16 frame_height, u16 *out_ids, s32 max_frames, u32 extra_flags) {

    TexStripDesc desc;
    s32 size;
    s32 fd;
    TexStripFile *file;
    s32 i;
    s32 count;
    s32 stride;

    size = drive_entry_stored_size(F5_PTR_GET(g_data_drive, void), strip_path);
    file = heap_alloc(size, 0);
    fd = drive_ring_post_open(0, F5_PTR_GET(g_data_drive, void), strip_path, 0);
    drive_ring_post_read(0, fd, 0, size, file);
    drive_ring_post_close(fd);

    relocate_tex_hdr_u1(&file->hdr);

    count = file->hdr.height / frame_height;
    if (count > max_frames) {
        count = max_frames;
    }
    file->hdr.height = frame_height;

    switch (file->hdr.flags & 7) {
    case F5_TEX_FMT_RGBA16:
        stride = file->hdr.width * 2;
        break;
    case F5_TEX_FMT_RGBA32:
        if (file->hdr.flags & 0x80000000) {
            stride = file->hdr.width * 4;
        } else {
            stride = file->hdr.width * 3;
        }
        break;
    case F5_TEX_FMT_I4:
        if (file->hdr.flags & 0x80000000) {
            stride = file->hdr.width;
        } else {
            stride = (file->hdr.width + 1) >> 1;
        }
        break;
    case F5_TEX_FMT_CI8:
    case F5_TEX_FMT_I8:
        stride = file->hdr.width;
        break;
    case F5_TEX_FMT_CI4:
        stride = (file->hdr.width + 1) >> 1;
        break;
    default:
        stride = 0;
        break;
    }

    stride *= frame_height;
    desc.entry_flags = 1;
    file->hdr.flags |= extra_flags;

    for (i = 0; i < count; i++) {
        sprintf(desc.name, "%s_%d", name_prefix, i);
        name_table_entry_walk(F5_PTR_GET(file->hdr.name, char), desc.name);
        *out_ids++ = tex_desc_relay(&desc, &file->hdr);
        file->hdr.ptrs[0] += stride;
    }
    heap_free(file);
}

s32 tex_load_raw_rm(void *file_path, u8 is_decal, u8 wrap_uv) {

    char name[0x40];
    TexRmHdr hdr;
    TexRmDesc desc;
    TexRmFileHdr *file;
    s32 pal_cnt;
    s32 ret;
    u32 flags;
    u32 fmt;

    file = asset_load_file(file_path, 0);
    if ((file->flags & 7) == 0) {
        pal_cnt = 16;
    } else if ((file->flags & 7) == 1) {
        pal_cnt = 256;
    } else {
        pal_cnt = 0;
    }

    mem_zero_dcache(&desc, 0x14);
    mem_zero_dcache(&hdr, sizeof(hdr));
    sprintf(name, "_RM%03d", g_tex_rm_counter++);

    hdr.width = file->width;
    hdr.height = file->height;
    hdr.mips = 1;
    F5_PTR_SET(hdr.name, char, name);
    flags = file->flags;
    if (is_decal != 0) {
        flags |= 0x20000000;
    }
    hdr.flags = flags;
    if (wrap_uv != 0) {
        flags |= 0x03000000;
    }
    hdr.flags = flags;
    hdr.r = file->r;
    hdr.g = file->g;
    hdr.b = file->b;
    hdr.a = 0xFF;

    fmt = file->flags & 7;
    if (fmt == 4 || fmt == 5 || fmt == 2 || fmt == 3) {
        F5_PTR_SET(hdr.data, void, file + 1);
    } else {
        u8 *payload = (u8 *)(file + 1);
        F5_PTR_SET(hdr.pal, void, payload);
        if (file->flags & 0x80000000) {
            F5_PTR_SET(hdr.data, void, payload + pal_cnt * 4);
        } else {
            F5_PTR_SET(hdr.data, void, payload + pal_cnt * 3);
        }
    }

    ret = tex_desc_relay(&desc, &hdr);
    heap_free(file);
    return ret;
}

void tex_hdr_relocate(TexRelocHdr *hdr, s32 base_offset) {
    s32 *mip_ptr;
    s32 mip_off;
    s32 pal_off;
    s32 name_off;
    s32 remaining;

    mip_ptr = hdr->ptrs;
    remaining = 7;
    do {
        mip_off = *mip_ptr;
        if (mip_off != 0) {
            *mip_ptr = mip_off + base_offset;
        }
        remaining -= 1;
        mip_ptr += 1;
    } while (remaining >= 0);
    pal_off = hdr->palette;
    if (pal_off != 0) {
        hdr->palette = pal_off + base_offset;
    }
    name_off = hdr->name;
    if (name_off != 0) {
        hdr->name = name_off + base_offset;
    }
}

s32 tex_load_single(void *file_path, char *override_name, u32 extra_flags) {

    TexSingleFile *file;
    TexSingleHdr *hdr;
    TexSingleDesc desc;
    s32 i;
    s32 ret;

    file = asset_load_file(file_path, 0);
    hdr = &file->hdr;
    for (i = 0; i < 8; i++) {
        if (hdr->ptrs[i] != 0) {
            hdr->ptrs[i] += (u32)hdr;
        }
    }
    if (hdr->palette != 0) {
        hdr->palette += (u32)hdr;
    }
    if (hdr->name_ptr != 0) {
        hdr->name_ptr += (u32)hdr;
    }
    file->hdr.flags |= extra_flags;
    desc.entry_flags = 1;
    if (override_name != NULL) {
        record_name_field_copy(desc.name, override_name, 0x10);
        file->hdr.name_ptr = (u32)desc.name;
    } else {
        record_name_field_copy(desc.name, (void *)file->hdr.name_ptr, 0x10);
    }
    ret = tex_desc_relay(&desc, &file->hdr);
    heap_free(file);
    return ret;
}
