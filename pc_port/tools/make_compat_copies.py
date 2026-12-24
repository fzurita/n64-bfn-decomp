#!/usr/bin/env python3
"""make_compat_copies.py — minimal host-runtime compat overlays for BFN's
263 unified retail TUs in decomp/src/matching/.

Because all BFN structs, pointer globals, pointer derefs, and BE subwords are
natively LP64-portable inside decomp/src/matching/ (keeping 100% VERIFY_ROM GREEN),
only 8 minimal host-runtime / libultra / host-concurrency overlays are needed:
  H1  libultra/io/pimgr.c       : 4B OSDevMgr.dma/edma, drop host-BSS __osPiDevMgr,
                                  ctor init __osCurrentHandle, export piEventQueue,
                                  save-state hook pc_state_pimgr_rw
  H2  libultra/io/devmgr.c      : 4B OSDevMgr.dma/edma call casts
  H3  libultra/io/vimgr.c       : 4B OSDevMgr.dma/edma, drop host-BSS __osViDevMgr,
                                  hoisted retrace + save-state hook pc_state_vimgr_rw
  H4  libultra/os/timerintr.c   : ctor init __osTimerList + pc_state_timerintr_rw
  H5  main/gfx/dl_renderer.c    : SMP unlock order + H12 empty-pop phys0 guard
  H7  main/io/heap.c            : signed pin-carve guard + pin-span reserve + pc_state_heap_rw
  H8  main/gfx/coldtbl_tex.c    : skip block-less in-flight node in coldtbl_reclaim_one
  H17 libultra/io/contreaddata.c: PIF recv button BE16 -> host mask swap
  H18 main/io/drive_mount.c     : route intra-TU drive_dma_* calls via --wrap hooks
"""
import argparse
import glob
import os
import sys

OSDEVMGR_OLD = (
    "    s32 (*dma)(s32, u32, void *, u32);\n"
    "    s32 (*edma)(OSPiHandle *, s32, u32, void *, u32);"
)
OSDEVMGR_NEW = (
    "    u32 dma; /* [pc_port H1] 4B guest layout (sizeof(OSDevMgr)==28) */\n"
    "    u32 edma;"
)

PIMGR_STATE_HOOK = """
/* [pc_port state] Save/restore file-static PI manager state. */
int pc_state_pimgr_rw(int save, void *buf, unsigned int *io_len)
{
    unsigned int need = (unsigned int)(sizeof(piEventBuf) + sizeof(piThread) + sizeof(piThreadStack));
    if (!buf) {
        if (io_len) *io_len = need;
        return 0;
    }
    if (io_len && *io_len < need) return -1;
    {
        unsigned char *p = (unsigned char *)buf;
        if (save) {
            __builtin_memcpy(p, piEventBuf, sizeof(piEventBuf)); p += sizeof(piEventBuf);
            __builtin_memcpy(p, &piThread, sizeof(piThread)); p += sizeof(piThread);
            __builtin_memcpy(p, piThreadStack, sizeof(piThreadStack));
        } else {
            __builtin_memcpy(piEventBuf, p, sizeof(piEventBuf)); p += sizeof(piEventBuf);
            __builtin_memcpy(&piThread, p, sizeof(piThread)); p += sizeof(piThread);
            __builtin_memcpy(piThreadStack, p, sizeof(piThreadStack));
        }
    }
    if (io_len) *io_len = need;
    return 0;
}
"""

VIMGR_STATE_HOOK = """
/* [pc_port state] Save/restore file-static VI manager state. */
int pc_state_vimgr_rw(int save, void *buf, unsigned int *io_len)
{
    unsigned int need = (unsigned int)(sizeof(s_vimgr_retrace) + sizeof(viEventBuf) +
                                       sizeof(viRetraceMsg) + sizeof(viCounterMsg) +
                                       sizeof(viThread) + sizeof(viThreadStack));
    if (!buf) {
        if (io_len) *io_len = need;
        return 0;
    }
    if (io_len && *io_len < need) return -1;
    {
        unsigned char *p = (unsigned char *)buf;
        if (save) {
            __builtin_memcpy(p, &s_vimgr_retrace, sizeof(s_vimgr_retrace)); p += sizeof(s_vimgr_retrace);
            __builtin_memcpy(p, viEventBuf, sizeof(viEventBuf)); p += sizeof(viEventBuf);
            __builtin_memcpy(p, &viRetraceMsg, sizeof(viRetraceMsg)); p += sizeof(viRetraceMsg);
            __builtin_memcpy(p, &viCounterMsg, sizeof(viCounterMsg)); p += sizeof(viCounterMsg);
            __builtin_memcpy(p, &viThread, sizeof(viThread)); p += sizeof(viThread);
            __builtin_memcpy(p, viThreadStack, sizeof(viThreadStack));
        } else {
            __builtin_memcpy(&s_vimgr_retrace, p, sizeof(s_vimgr_retrace)); p += sizeof(s_vimgr_retrace);
            __builtin_memcpy(viEventBuf, p, sizeof(viEventBuf)); p += sizeof(viEventBuf);
            __builtin_memcpy(&viRetraceMsg, p, sizeof(viRetraceMsg)); p += sizeof(viRetraceMsg);
            __builtin_memcpy(&viCounterMsg, p, sizeof(viCounterMsg)); p += sizeof(viCounterMsg);
            __builtin_memcpy(&viThread, p, sizeof(viThread)); p += sizeof(viThread);
            __builtin_memcpy(viThreadStack, p, sizeof(viThreadStack));
        }
    }
    if (io_len) *io_len = need;
    return 0;
}
"""


def transform_file(rel: str, text: str):
    fired = []

    if rel == "libultra/io/pimgr.c":
        if OSDEVMGR_OLD in text:
            text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
            fired.append("H1-devmgr-4B")
        for old, new, tag in (
            (
                "OSDevMgr __osPiDevMgr = { 0 };\n",
                "/* [pc_port H1] __osPiDevMgr bound in guest mirror via data_symbols.S */\n",
                "H1-drop-bss-devmgr",
            ),
            (
                "static OSMesgQueue piEventQueue ;",
                "OSMesgQueue piEventQueue; /* [pc_port H1] exported for host PI poller */",
                "H1-export-piEventQueue",
            ),
            (
                "u32 __osCurrentHandle[2] = { (u32)&CartRomHandle, (u32)&LeoDiskHandle };",
                "u32 __osCurrentHandle[2]; /* [pc_port H1] ctor-initialized on LP64 */\n"
                "__attribute__((constructor)) static void pc_init_current_handle(void) {\n"
                "    __osCurrentHandle[0] = (u32)(unsigned long)&CartRomHandle;\n"
                "    __osCurrentHandle[1] = (u32)(unsigned long)&LeoDiskHandle;\n"
                "}",
                "H1-ctor-current-handle",
            ),
            (
                "    __osPiDevMgr.dma = osPiRawStartDma;\n"
                "    __osPiDevMgr.edma = osEPiRawStartDma;",
                "    __osPiDevMgr.dma = (u32)(unsigned long)osPiRawStartDma;\n"
                "    __osPiDevMgr.edma = (u32)(unsigned long)osEPiRawStartDma;",
                "H1-dma-cast",
            ),
        ):
            assert old in text, f"H1 anchor missing in {rel}: {old!r}"
            text = text.replace(old, new, 1)
            fired.append(tag)
        text = text + PIMGR_STATE_HOOK

    if rel == "libultra/io/devmgr.c":
        assert OSDEVMGR_OLD in text, f"H2 OSDevMgr missing in {rel}"
        text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
        for old, new in (
            ("ret = dm->dma(", "ret = ((s32 (*)(s32, u32, void *, u32))(unsigned long)dm->dma)("),
            ("ret = dm->edma(", "ret = ((s32 (*)(OSPiHandle *, s32, u32, void *, u32))(unsigned long)dm->edma)("),
        ):
            assert old in text, f"H2 call anchor missing in {rel}: {old!r}"
            text = text.replace(old, new)
        fired.append("H2-devmgr-4B")

    if rel == "libultra/io/vimgr.c":
        assert OSDEVMGR_OLD in text, f"H3 OSDevMgr missing in {rel}"
        text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
        for old, new, tag in (
            (
                "OSDevMgr __osViDevMgr = { 0 };\n",
                "/* [pc_port H3] __osViDevMgr bound in guest mirror via data_symbols.S */\n",
                "H3-drop-bss-videvmgr",
            ),
            (
                "static OSIoMesg viCounterMsg ;",
                "static OSIoMesg viCounterMsg ;\nstatic u16 s_vimgr_retrace;",
                "H3-hoist-retrace",
            ),
            (
                "    static u16 retrace;\n",
                "",
                "H3-drop-local-retrace",
            ),
        ):
            assert old in text, f"H3 anchor missing in {rel}: {old!r}"
            text = text.replace(old, new, 1)
            fired.append(tag)
        text = text.replace("retrace =", "s_vimgr_retrace =")
        text = text.replace("retrace--", "s_vimgr_retrace--")
        text = text.replace("(retrace == 0)", "(s_vimgr_retrace == 0)")
        text = text + VIMGR_STATE_HOOK
        fired.append("H3-devmgr-4B")

    if rel == "libultra/os/timerintr.c":
        old = "u32 __osTimerList = (u32)&__osBaseTimer;"
        new = (
            "u32 __osTimerList; /* [pc_port H4] ctor-initialized on LP64 */\n"
            "__attribute__((constructor)) static void pc_init_timer_list(void) {\n"
            "    __osTimerList = (u32)(unsigned long)&__osBaseTimer;\n"
            "}"
        )
        assert old in text, f"H4 anchor missing in {rel}"
        text = text.replace(old, new, 1)
        fired.append("H4-ctor-timerlist")

    if rel == "libultra/io/contreaddata.c":
        old = "        data->button = readformat.button;"
        new = "        data->button = (u16)((readformat.button << 8) | (readformat.button >> 8)); /* [pc_port H17] */"
        assert old in text, f"H17 anchor missing in {rel}"
        text = text.replace(old, new, 1)
        fired.append("H17-contread-bswap16")

    if rel == "main/io/heap.c":
        # Signed pin-carve guard + save-state metadata stub
        old_91 = "            if ((avail - sz) >= 0x21U)"
        new_91 = "            if (((s32)(avail - sz)) >= 0x21) /* [pc_port H7] signed pin-carve guard */"
        idx_reinit = text.find("void heap_region_reinit_and_reserve_descs")
        idx_91 = text.find(old_91, idx_reinit) if idx_reinit >= 0 else -1
        assert idx_reinit >= 0 and idx_91 >= 0, f"H7 anchor missing in {rel}"
        text = text[:idx_91] + new_91 + text[idx_91 + len(old_91):]
        text += (
            "\nstatic u32 s_pc_tertiary_fb_base = 0;\n"
            "static u32 s_pc_tertiary_fb_size = 0;\n"
            "void pc_state_heap_rw(int save, u32 *base, u32 *size)\n"
            "{\n"
            "    if (save) { if (base) *base = s_pc_tertiary_fb_base; if (size) *size = s_pc_tertiary_fb_size; }\n"
            "    else { if (base) s_pc_tertiary_fb_base = *base; if (size) s_pc_tertiary_fb_size = *size; }\n"
            "}\n"
        )
        fired.append("H7-heap-reinit")

    if rel == "main/gfx/coldtbl_tex.c":
        old = "if (cur->age != 0 && cur->pinned == 0 && (best == 0 || cur->age >= best->age)) {"
        new = "if (cur->age != 0 && cur->pinned == 0 && cur->block_ptr != 0 && (best == 0 || cur->age >= best->age)) { /* [pc_port H8] */"
        assert old in text, f"H8 anchor missing in {rel}"
        text = text.replace(old, new, 1)
        fired.append("H8-reclaim-nonnull-block")

    if rel == "main/gfx/dl_renderer.c":
        old_pop = "    dl_arena_freelist_pp = F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->next;"
        new_pop = (
            "    if (c == 0) c = F5_PTR(DisplayListChunk, 0x80000000u); /* [pc_port H12] */\n"
            "    dl_arena_freelist_pp = F5_PTR(DisplayListChunk, dl_arena_freelist_pp ? dl_arena_freelist_pp : 0x80000000u)->next;"
        )
        assert text.count(old_pop) == 1, f"H12 anchor missing in {rel}"
        text = text.replace(old_pop, new_pop, 1)
        fired.append("H12-chunkpop-phys0")
        # H5 SMP unlock order (zero recursion/owner BEFORE osSendMesg)
        n_smp = 0
        for old_u, new_u in (
            (
                "        osSendMesg(&resource_mgr_port, 0, 0);\n"
                "        dl_mutex_recursion_count = 0;\n"
                "        dl_mutex_owner_tcb_w = 0;",
                "        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */\n"
                "        dl_mutex_owner_tcb_w = 0;\n"
                "        __sync_synchronize();\n"
                "        osSendMesg(&resource_mgr_port, 0, 0);",
            ),
            (
                "            osSendMesg(&resource_mgr_port, 0, 0);\n"
                "            dl_mutex_recursion_count = 0;\n"
                "            dl_mutex_owner_tcb_w = 0;",
                "            dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */\n"
                "            dl_mutex_owner_tcb_w = 0;\n"
                "            __sync_synchronize();\n"
                "            osSendMesg(&resource_mgr_port, 0, 0);",
            ),
            (
                "        osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);\n"
                "        dl_mutex_recursion_count = 0;\n"
                "        dl_mutex_owner_tcb_w = 0;",
                "        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */\n"
                "        dl_mutex_owner_tcb_w = 0;\n"
                "        __sync_synchronize();\n"
                "        osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);",
            ),
        ):
            cnt = text.count(old_u)
            if cnt:
                text = text.replace(old_u, new_u)
                n_smp += cnt
        if n_smp:
            fired.append(f"H5-smp-dl-unlock(x{n_smp})")

    if rel == "main/io/drive_mount.c":
        proto_old = (
            "s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);\n"
            "void drive_dma_remainder_chunk_pump(s32 slot);"
        )
        proto_new = (
            "s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);\n"
            "void drive_dma_remainder_chunk_pump(s32 slot);\n"
            "/* [pc_port H18] GNU ld --wrap does not intercept intra-TU calls */\n"
            "extern s32 __wrap_drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);\n"
            "extern void __wrap_drive_dma_remainder_chunk_pump(s32 slot);"
        )
        assert proto_old in text, f"H18 proto anchor missing in {rel}"
        text = text.replace(proto_old, proto_new, 1)
        n_req = text.count("= drive_dma_read_slot_request(")
        n_pump = text.count("  drive_dma_remainder_chunk_pump(")
        assert n_req >= 6 and n_pump >= 4, f"H18 call counts unexpected: req={n_req} pump={n_pump}"
        text = text.replace("= drive_dma_read_slot_request(", "= __wrap_drive_dma_read_slot_request(")
        text = text.replace("  drive_dma_remainder_chunk_pump(", "  __wrap_drive_dma_remainder_chunk_pump(")
        fired.append(f"H18-wrap-drive-dma(req={n_req},pump={n_pump})")

    return text, fired


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--src", default=os.path.normpath(os.path.join(here, "../../decomp/src/matching")))
    ap.add_argument("--out", default=os.path.normpath(os.path.join(here, "../src/matched_compat")))
    a = ap.parse_args()

    os.makedirs(a.out, exist_ok=True)
    written = 0
    for fp in sorted(glob.glob(os.path.join(a.src, "**/*.c"), recursive=True)):
        rel = os.path.relpath(fp, a.src)
        orig = open(fp, "r", errors="replace").read()
        new_text, fired = transform_file(rel, orig)
        if fired:
            dst = os.path.join(a.out, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, "w") as out_f:
                out_f.write(new_text)
            written += 1
            print(f"  {rel:40s} -> {', '.join(fired)}", file=sys.stderr)
    print(f"make_compat_copies: emitted {written} minimal host-runtime overlays -> {a.out}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
