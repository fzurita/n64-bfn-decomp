#!/usr/bin/env python3
"""gen_data_layout.py — generate compiler-verified typed endianness spans
for static BFN ELF .main.data and .ovl.data (pc_port/src/loader/pc_data_layout_table.c).

Each byte of .main.data and .ovl.data gets an exact element width in {1, 2, 4, 8}:
  1 = raw bytes / strings / u8 / s8 / char (copied verbatim, zero swap)
  2 = u16 / s16 (bswap16 every 2 bytes)
  4 = u32 / s32 / f32 / pointers / fnptrs (bswap32 every 4 bytes)
  8 = u64 / s64 / f64 / double (bswap64 every 8 bytes)

Handles ALL BFN mixed-field .data tables declaratively (OSViMode, __OSViContext,
OSDevMgr, ModeCfg, FontBankInit, UiScreenCfg, UiIconEntry, LevelConfigEntry,
RSP ucode data blobs) so pc_loader.c needs ZERO hardcoded hex VMA fixup blocks!
"""
import argparse
import bisect
import glob
import os
import re
import struct
import subprocess
import sys
import tempfile


def read_elf32_sections(elf_path):
    data = open(elf_path, "rb").read()
    assert data[:6] == b"\x7fELF\x01\x02", f"{elf_path}: not ELF32-BE"
    shoff = struct.unpack_from(">I", data, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 46)
    shstr_off = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)[0]
    secs = {}
    for i in range(shnum):
        off = shoff + i * shentsize
        name_off, stype, flags, addr, foff, size = struct.unpack_from(">IIIIII", data, off)
        end = data.find(b"\x00", shstr_off + name_off)
        name = data[shstr_off + name_off:end].decode("ascii", "ignore")
        if name in (".main.data", ".ovl.data"):
            secs[name] = (addr, size, data[foff:foff + size])
    return secs


def extract_dwarf_structs(inc_dir):
    """Compile BFN headers + libultra/BFN static data table structs with GCC -g -gdwarf-4
    and parse DWARF DIEs into {type_name: (sizeof, [width_per_byte])}."""
    headers = [
        os.path.basename(p)
        for p in sorted(glob.glob(os.path.join(inc_dir, "*.h")))
        if os.path.basename(p) not in ("types.h", "f5_fpu_intrinsics.h")
    ]
    bfn_static_structs_c = """
#include "types.h"
typedef struct {
    u32 ctrl, width, burst, vSync, hSync, leap, hStart, xScale, vCurrent;
} OSViCommonRegs;
typedef struct {
    u32 origin, yScale, vStart, vBurst, vIntr;
} OSViFieldRegs;
typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;
typedef struct {
    u16 state;
    u16 retraceCount;
    u32 framep;
    u32 modep;
    u32 control;
    u32 msgq;
    u32 msg;
    u32 rdp_yScale;
    u32 x_scale;
    u32 y_scale;
    u32 f28;
    u32 f2c;
    u32 pad2c;
} __OSViContext;
typedef struct {
    s32 active;
    u32 thread, cmdQueue, evtQueue, acsQueue, dma, edma;
} OSDevMgr;
typedef struct {
    u16 width;
    u16 height;
    u8 aa;
    u8 dither;
    u8 fb_count;
    u8 clear_r;
    u8 clear_g;
    u8 clear_b;
    u16 mode_flags;
    u16 w12;
    u16 w14;
    u16 w16;
    u8 pad12[2];
    u32 f14;
    u32 f18;
    u16 w1c;
    u8 pad1e[2];
    u32 f20;
    u32 f24;
} BfnUiScreenCfg;
typedef struct {
    u32 ptr00;
    u8 b04[4];
    u32 w08, w0c, w10, w14, w18, w1c;
    u16 scale20;
    u8 b22[2];
    u32 w24;
    u8 pad28[4];
    u32 w2c;
} BfnFontBankInit;
typedef struct {
    u16 count;
    u8 pad02[2];
    u32 file_name;
    u16 w;
    u16 h;
    u32 flags;
    u32 ptr10;
    s16 start_idx;
    s16 pad16;
} BfnUiIconEntry;
typedef struct {
    u8 mode;
    u8 pad01[3];
    u32 start_val;
    u32 end_val;
    u32 delay_in;
    u32 delay_out;
    u32 duration;
    u32 elapsed;
} BfnUiAnimTrack;
typedef struct {
    u32 font_idx;
    u32 x, y, sx, sy;
    u8 color[4];
    u32 has_shadow;
    u8 shadow_params[4];
    u8 shadow_color[4];
    s8 spacing_x;
    s8 spacing_y;
    u16 flags;
} BfnUiTextStyle;
typedef struct {
    u8 b00[4];
    u16 h04, h06, h08, h0a, h0c;
    u8 b0e[2];
    u32 w10, w14, w18, w1c, w20, w24;
    u8 rgba28[4];
    u32 f2c;
    u32 w30;
    u8 b34[4];
    u32 w38, w3c;
    u8 b40[8];
    u16 h48;
    u8 b4a[2];
    u32 w4c, w50, w54, w58;
    u8 b5c[4];
} BfnLevelConfig;
typedef struct {
    u32 name;
    u16 lo;
    u16 hi;
} BfnExhaustFlutter;
typedef struct {
    u8 tag;
    u8 count;
    u8 pad02[2];
    u32 sx;
    u32 sy;
    u32 sz;
    u8 rgba[4];
} BfnFlareType;
typedef struct {
    u16 x0, y0, x1, y1;
    u8 rgba[4];
} BfnColorRect;
typedef struct {
    u16 w, h;
    u8 b04[4];
    u32 f08[16];
} BfnModeCfgDummy;
typedef struct {
    u32 w00, w04;
    u16 h08;
    u8 b0a[2];
    u16 h0c[12];
    u8 rgba24[4];
} BfnShadowPoly;
typedef struct {
    u16 sfx_id;
    u8 vol;
    u8 pri;
    u32 min_dist;
    u32 max_dist;
} BfnWeaponSfxEntry;
typedef struct {
    u16 song_id;
    u8 vol;
    u8 pri;
    u32 max_dist;
    u32 min_dist;
    u32 min_speed;
    u32 speed_range;
    u16 max_pitch;
    u16 fx_ex_id;
} BfnActorSfxEntry;
typedef struct {
    u8 count;
    u8 pad[3];
    u32 defs_ptr;
} BfnEmitterCfg;
typedef struct {
    u32 tag_id;
    u8 flags;
    u8 pad[3];
    u32 f[5];
} BfnEmitterDef;
typedef struct {
    u32 next;
    u8 enabled;
    u8 pad[15];
    u32 rest[15];
} BfnRspLightSource;
typedef struct {
    u32 time;
    s32 sfx_idx;
    u32 duration;
    u8 params[8];
} BfnFireworkShowEvent;
typedef struct {
    u16 id;
    u16 slot;
    s32 button_mask;
} BfnControllerMapEntry;
OSViMode _u0; __OSViContext _u1; OSDevMgr _u2;
BfnUiScreenCfg _u3; BfnFontBankInit _u4; BfnUiIconEntry _u5; BfnLevelConfig _u6;
BfnExhaustFlutter _u7; BfnFlareType _u8; BfnColorRect _u9;
BfnUiAnimTrack _u10; BfnUiTextStyle _u11; BfnShadowPoly _u12;
BfnWeaponSfxEntry _u13; BfnActorSfxEntry _u14; BfnEmitterCfg _u15;
BfnEmitterDef _u16; BfnRspLightSource _u17; BfnFireworkShowEvent _u18;
BfnControllerMapEntry _u19;
"""
    units = []
    for h in headers:
        units.append((h, f'#include "types.h"\n#include "{h}"\nint _dummy;\n'))
    units.append(("bfn_static_structs", bfn_static_structs_c))

    layouts = {}
    die_re = re.compile(r"^\s*<(\d+)><([0-9a-f]+)>:\s+Abbrev Number:\s+\d+\s+\((DW_TAG_\w+)\)")
    attr_re = re.compile(r"^\s*<[0-9a-f]+>\s+(DW_AT_\w+)\s*:\s*(.*)$")

    with tempfile.TemporaryDirectory() as td:
        for tag_name, src in units:
            cpath = os.path.join(td, tag_name.replace(".", "_") + ".c")
            opath = cpath + ".o"
            open(cpath, "w").write(src)
            r = subprocess.run(
                ["gcc", "-m64", "-std=gnu99", "-g", "-gdwarf-4",
                 "-fno-eliminate-unused-debug-types", "-w",
                 "-DF5_HOST_PORT=1", "-DF5_HOST_LP64=1", "-D_LANGUAGE_C",
                 f"-I{inc_dir}", "-c", cpath, "-o", opath],
                capture_output=True, text=True,
            )
            if r.returncode != 0:
                continue
            dump = subprocess.run(
                ["readelf", "--debug-dump=info", opath],
                capture_output=True, text=True, check=True,
            ).stdout

            dies = {}
            children = {}
            stack = []
            cur = None
            for line in dump.splitlines():
                m = die_re.match(line)
                if m:
                    lvl = int(m.group(1))
                    off = int(m.group(2), 16)
                    tag = m.group(3)
                    cur = {"tag": tag, "off": off, "lvl": lvl}
                    dies[off] = cur
                    while stack and stack[-1][0] >= lvl:
                        stack.pop()
                    if stack:
                        children.setdefault(stack[-1][1], []).append(off)
                    stack.append((lvl, off))
                    continue
                if cur is not None:
                    am = attr_re.match(line)
                    if am:
                        cur[am.group(1)] = am.group(2).strip()

            def ref_off(val):
                m = re.search(r"<0x([0-9a-f]+)>", val or "")
                return int(m.group(1), 16) if m else None

            def name_of(d):
                v = d.get("DW_AT_name", "")
                if ":" in v:
                    v = v.split(":")[-1].strip()
                return v

            def int_of(v):
                if v is None:
                    return 0
                m = re.search(r"(-?(?:0x[0-9a-fA-F]+|\d+))", v)
                return int(m.group(1), 0) if m else 0

            def layout_of(toff):
                d = dies.get(toff)
                if not d:
                    return (0, [])
                tag = d["tag"]
                if tag in ("DW_TAG_typedef", "DW_TAG_const_type", "DW_TAG_volatile_type"):
                    sub = ref_off(d.get("DW_AT_type"))
                    return layout_of(sub) if sub else (0, [])
                if tag == "DW_TAG_base_type":
                    sz = int_of(d.get("DW_AT_byte_size"))
                    w = sz if sz in (1, 2, 4, 8) else 1
                    return (sz, [w] * sz)
                if tag == "DW_TAG_pointer_type":
                    sz = int_of(d.get("DW_AT_byte_size")) or 4
                    return (sz, [4] * sz)
                if tag == "DW_TAG_enumeration_type":
                    sz = int_of(d.get("DW_AT_byte_size")) or 4
                    return (sz, [sz if sz in (1, 2, 4, 8) else 4] * sz)
                if tag == "DW_TAG_array_type":
                    sub = ref_off(d.get("DW_AT_type"))
                    esz, ew = layout_of(sub)
                    cnt = 1
                    for ch_off in children.get(toff, []):
                        ch = dies[ch_off]
                        if ch["tag"] == "DW_TAG_subrange_type" and "DW_AT_upper_bound" in ch:
                            cnt *= (int_of(ch["DW_AT_upper_bound"]) + 1)
                    return (esz * cnt, ew * cnt)
                if tag == "DW_TAG_structure_type":
                    sz = int_of(d.get("DW_AT_byte_size"))
                    arr = [1] * sz
                    for ch_off in children.get(toff, []):
                        ch = dies[ch_off]
                        if ch["tag"] != "DW_TAG_member":
                            continue
                        moff = int_of(ch.get("DW_AT_data_member_location"))
                        mtype = ref_off(ch.get("DW_AT_type"))
                        msz, mw = layout_of(mtype)
                        for k in range(min(msz, sz - moff)):
                            arr[moff + k] = mw[k]
                    return (sz, arr)
                if tag == "DW_TAG_union_type":
                    sz = int_of(d.get("DW_AT_byte_size"))
                    best_w = None
                    best_score = -1
                    for ch_off in children.get(toff, []):
                        ch = dies[ch_off]
                        if ch["tag"] != "DW_TAG_member":
                            continue
                        mtype = ref_off(ch.get("DW_AT_type"))
                        msz, mw = layout_of(mtype)
                        is_struct = dies.get(mtype, {}).get("tag") == "DW_TAG_structure_type"
                        score = (100 if is_struct else 0) + sum(1 for x in mw if x < 4)
                        if score > best_score and msz == sz:
                            best_score = score
                            best_w = mw
                    if best_w is not None:
                        return (sz, best_w)
                    return (sz, [4] * sz if sz % 4 == 0 else [1] * sz)
                return (0, [])

            PRIM_NAMES = {
                "u8", "s8", "char", "unsigned char", "signed char", "byte",
                "u16", "s16", "short", "unsigned short", "signed short", "ushort",
                "u32", "s32", "int", "uint", "uInt", "unsigned int", "f32", "float",
                "F5Ptr32", "OSIntMask", "vu8", "vs8", "vu16", "vs16", "vu32", "vs32",
                "u64", "s64", "f64", "double", "long long", "unsigned long long", "OSTime",
                "int8_t", "uint8_t", "int16_t", "uint16_t", "int32_t", "uint32_t",
                "int64_t", "uint64_t", "uintptr_t", "intptr_t", "size_t", "ptrdiff_t",
            }
            for off, d in dies.items():
                if d["tag"] in ("DW_TAG_typedef", "DW_TAG_structure_type"):
                    nm = name_of(d)
                    if nm and nm not in layouts and nm not in PRIM_NAMES:
                        sz, w = layout_of(off)
                        if sz > 0:
                            layouts[nm] = (sz, w)
    return layouts


def parse_map_chunks(map_path):
    txt = open(map_path).read()
    chunks = []
    for sec in (".main.data", ".ovl.data"):
        idx = txt.find(f"\n{sec} ")
        if idx < 0:
            continue
        end = txt.find("\n.", idx + 10)
        blk = txt[idx:end]
        for l in blk.splitlines():
            mm = re.match(r"^\s+(\.[a-zA-Z0-9_.$]+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(build/\S+)", l)
            if mm:
                sn, va, sz, obj = mm.group(1), int(mm.group(2), 16), int(mm.group(3), 16), mm.group(4)
                chunks.append((sec, va, sz, sn, obj))
    return chunks


def extract_c_string_literals(c_path):
    txt = open(c_path, errors="ignore").read()
    txt = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
    txt = re.sub(r"//.*", "", txt)
    out = set()
    for m in re.finditer(r'(?:"(?:\\.|[^"\\])*"\s*)+', txt):
        raw = m.group(0)
        parts = re.findall(r'"((?:\\.|[^"\\])*)"', raw)
        joined = "".join(parts)
        try:
            b = joined.encode("latin1").decode("unicode_escape").encode("latin1") + b"\x00"
            if len(b) >= 2:
                out.add(b)
        except Exception:
            pass
    return out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    rb = os.path.normpath(os.path.join(here, "../../decomp"))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--elf", default=os.path.join(rb, "build/bfn_game.elf"))
    ap.add_argument("--map", default=os.path.join(rb, "build/bfn_game.map"))
    ap.add_argument("--out", default=os.path.normpath(os.path.join(
        here, "../src/loader/pc_data_layout_table.c")))
    a = ap.parse_args()

    secs = read_elf32_sections(a.elf)
    layouts = extract_dwarf_structs(os.path.join(rb, "include"))
    print(f"gen_data_layout: extracted {len(layouts)} DWARF struct layouts", file=sys.stderr)

    wmap = {sec: bytearray([4] * sz) for sec, (base, sz, _) in secs.items()}

    def sec_of(va):
        for sec, (base, sz, _) in secs.items():
            if base <= va < base + sz:
                return sec, base, sz
        return None, 0, 0

    def stamp(va, widths):
        sec, base, sz = sec_of(va)
        if not sec:
            return
        off = va - base
        wm = wmap[sec]
        for k, w in enumerate(widths):
            if 0 <= off + k < sz:
                wm[off + k] = w

    def stamp_const(va, length, width):
        stamp(va, [width] * length)

    elf_nm = subprocess.run(["nm", "-n", a.elf], capture_output=True, text=True, check=True).stdout
    sym_to_va = {}
    sec_sym_addrs = {s: set() for s in secs}
    fn_vas = set()
    ptr_target_vas = set()
    for l in elf_nm.splitlines():
        p = l.split()
        if len(p) == 3:
            va = int(p[0], 16)
            typ, nm = p[1], p[2]
            if typ in ("T", "t") and (0x40000400 <= va < 0x4004b700 or 0x41000000 <= va < 0x410e5000):
                fn_vas.add(va)
            elif typ in ("D", "d", "R", "r", "A", "B", "b"):
                if not nm.startswith("__sn64") and (0x4004b000 <= va < 0x40200000 or 0x410d0000 <= va < 0x41300000):
                    ptr_target_vas.add(va)
            if typ in ("D", "d", "R", "r", "A"):
                sec, base, sz = sec_of(va)
                if sec:
                    sym_to_va[nm] = va
                    if not nm.startswith("__sn64"):
                        sec_sym_addrs[sec].add(va)

    sorted_addrs = {s: sorted(v) for s, v in sec_sym_addrs.items()}
    chunks = parse_map_chunks(a.map)
    chunks_by_sec = {}
    for csec, cva, csz, csn, cobj in chunks:
        chunks_by_sec.setdefault(csec, []).append((cva, cva + csz, csn, cobj))
    for csec in chunks_by_sec:
        chunks_by_sec[csec].sort()

    def chunk_end_of(va):
        sec, base, sz = sec_of(va)
        if not sec:
            return va
        for clo, chi, _, _ in chunks_by_sec.get(sec, ()):
            if clo <= va < chi:
                return chi
        return base + sz

    def span_until_next_sym(va, stop_before_ptrs=False):
        sec, base, sz = sec_of(va)
        if not sec:
            return 0
        arr = sorted_addrs[sec]
        idx = bisect.bisect_right(arr, va)
        nxt = arr[idx] if idx < len(arr) else base + sz
        nxt = min(nxt, chunk_end_of(va))
        if stop_before_ptrs and nxt > va:
            raw = secs[sec][2]
            p_va = (va + 3) & ~3
            if p_va == va:
                p_va += 4
            while p_va + 4 <= nxt:
                wval = struct.unpack_from(">I", raw, p_va - base)[0]
                if wval in fn_vas or wval in ptr_target_vas:
                    nxt = p_va
                    break
                p_va += 4
        return max(0, nxt - va)

    # Track verified ASCII string bytes so the fnptr-lock pass never overrides
    # legitimate ASCII strings (e.g. "A\0\0\0" == 0x41000000 == overlay_main).
    str_mask = {sec: bytearray(sz) for sec, (_, sz, _) in secs.items()}

    def mark_str(va, length):
        sec, base, sz = sec_of(va)
        if not sec:
            return
        off = va - base
        sm = str_mask[sec]
        for k in range(length):
            if 0 <= off + k < sz:
                sm[off + k] = 1

    # 1. Parse C extern declarations across matching/**/*.c and include/*.h
    c_decls = {}
    decl_re = re.compile(
        r"^\s*extern\s+(?:const\s+)?(?:volatile\s+)?([^;()]+?)\s+([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*;",
        re.M,
    )
    all_c = sorted(glob.glob(os.path.join(rb, "src/**/*.c"), recursive=True))
    all_h = sorted(glob.glob(os.path.join(rb, "include/*.h")))
    for f in all_c + all_h:
        txt = open(f, errors="ignore").read()
        for m in decl_re.finditer(txt):
            nm = m.group(2)
            if nm in sym_to_va:
                ty = re.sub(r"\s+", " ", m.group(1).strip())
                arr = m.group(3) or ""
                c_decls.setdefault(nm, set()).add((ty, arr))

    str_funcs = (
        "sprintf|fmt_snprintf|res_load_by_name|dir_tree_find_entry_by_name|"
        "drive_mount_load|drive_ring_post_open|engine_task_alloc_thunk|"
        "inflateInit_|inflateInit2_|strcmp|strncmp|strchr|str_char_search|"
        "strlen|get_string_length|strcpy|strncpy|strcat|string_compare_strlen_bound|"
        "drive_entry_stored_size|hob_model_load|hob_model_find_simple|hob_model_find|"
        "hob_inst_create|model_asset_load_by_name|asset_load_file|tex_load_single|"
        "backdrop_load_tiled|opkg_cache_load_entry|ui_icon_texture_load_file"
    )
    str_call_re = re.compile(r"\b(?:" + str_funcs + r")\s*\(([^;\n]{1,220})\)")
    str_syms = set()
    for f in all_c:
        txt = open(f, errors="ignore").read()
        for m in str_call_re.finditer(txt):
            args = m.group(1)
            for idm in re.finditer(r"&?\s*\b([A-Za-z_]\w*)\b", args):
                nm = idm.group(1)
                if nm in sym_to_va:
                    va = sym_to_va[nm]
                    sec, base, sz = sec_of(va)
                    raw = secs[sec][2]
                    off = va - base
                    j = 0
                    while off + j < sz and 0x20 <= raw[off + j] < 0x7f and j < 128:
                        j += 1
                    if j >= 1 and off + j < sz and raw[off + j] == 0:
                        str_syms.add(nm)

    # 2. Apply raw `.byte` directives in main_data_*.s and ovl_data_*.s BEFORE authoritative C/DWARF types
    for f in sorted(glob.glob(os.path.join(rb, "src/*/*_data_*.s"))):
        lines = open(f).readlines()
        m0 = re.search(r"\(0x([0-9a-f]+)\.\.", lines[0])
        if not m0:
            continue
        cur = int(m0.group(1), 16)
        for l in lines:
            if re.match(r"^\s*\.word\b", l):
                cur += 4 * (l.count(",") + 1)
            elif re.match(r"^\s*\.byte\b", l):
                nb = l.count(",") + 1
                stamp_const(cur, nb, 1)
                cur += nb

    # 3. Apply primitive and struct C declarations
    PRIM_W = {
        "u8": 1, "s8": 1, "char": 1, "unsigned char": 1, "signed char": 1, "byte": 1,
        "u16": 2, "s16": 2, "short": 2, "unsigned short": 2, "signed short": 2, "ushort": 2,
        "u32": 4, "s32": 4, "int": 4, "uint": 4, "uInt": 4, "unsigned int": 4, "f32": 4, "float": 4,
        "F5Ptr32": 4, "OSIntMask": 4,
        "u64": 8, "s64": 8, "f64": 8, "double": 8, "long long": 8, "unsigned long long": 8, "OSTime": 8,
    }

    for nm, decls in sorted(c_decls.items(), key=lambda x: sym_to_va[x[0]]):
        va = sym_to_va[nm]
        has_struct = any(
            re.sub(r"^(?:struct|const|volatile)\s+", "", ty).strip() in layouts
            for ty, _ in decls
        )
        if has_struct:
            continue
        # Never let an unsized opaque `extern u8 sym[];` override 4B words when
        # `sym` is also declared with a non-1B type (4B/2B/8B/struct/pointer).
        has_non1b = any(
            PRIM_W.get(re.sub(r"^(?:const|volatile)\s+", "", ty).strip(), 4) != 1
            for ty, _ in decls
        )
        best_w = None
        best_cnt = None
        is_char_unsized = False
        for ty, arr in decls:
            tclean = re.sub(r"^(?:const|volatile)\s+", "", ty).strip()
            if tclean in PRIM_W and PRIM_W[tclean] != 4:
                w = PRIM_W[tclean]
                cnt = None
                if arr:
                    dims = re.findall(r"\[([^\]]*)\]", arr)
                    if dims and all(re.match(r"^\s*(?:\d+|0x[0-9a-fA-F]+)\s*$", d) for d in dims):
                        cnt = 1
                        for d in dims:
                            cnt *= int(d.strip(), 0)
                    else:
                        cnt = -1
                if w == 1 and cnt == -1 and has_non1b:
                    continue
                if best_w is None or (w in (2, 8) and best_w == 1):
                    best_w = w
                    best_cnt = cnt
                    is_char_unsized = (tclean == "char" and cnt == -1)
        if best_w is not None:
            if best_cnt is None:
                length = best_w
            elif best_cnt > 0:
                length = best_cnt * best_w
            elif is_char_unsized:
                # For unsized `extern const char sym[];`, stamp only through its
                # NUL terminator + 4B pad so it never clobbers adjacent .rodata floats.
                sec, base, sz = sec_of(va)
                raw = secs[sec][2]
                off = va - base
                j = 0
                while off + j < sz and 0x20 <= raw[off + j] < 0x7f and j < 512:
                    j += 1
                if j >= 1 and off + j < sz and raw[off + j] == 0:
                    j += 1
                    while off + j < sz and raw[off + j] == 0 and ((off + j) % 4) != 0:
                        j += 1
                    length = j
                    mark_str(va, length)
                else:
                    continue
            else:
                length = (span_until_next_sym(va, stop_before_ptrs=(best_w != 4)) // best_w) * best_w
                if length == 0:
                    length = best_w
            stamp_const(va, length, best_w)

    for nm, decls in sorted(c_decls.items(), key=lambda x: sym_to_va[x[0]]):
        va = sym_to_va[nm]
        chosen = None
        for ty, arr in decls:
            tclean = re.sub(r"^(?:struct|const|volatile)\s+", "", ty).strip()
            if tclean in layouts:
                cnt = None
                if arr:
                    dims = re.findall(r"\[([^\]]*)\]", arr)
                    if dims and all(re.match(r"^\s*(?:\d+|0x[0-9a-fA-F]+)\s*$", d) for d in dims):
                        cnt = 1
                        for d in dims:
                            cnt *= int(d.strip(), 0)
                    else:
                        cnt = -1
                if chosen is None or layouts[tclean][0] > layouts[chosen[0]][0]:
                    chosen = (tclean, cnt)
        if not chosen:
            continue
        tname, cnt = chosen
        ssz, sw = layouts[tname]
        if cnt is None:
            n = 1
        elif cnt > 0:
            n = cnt
        else:
            sp = span_until_next_sym(va)
            n = max(1, sp // ssz)
        for i in range(n):
            stamp(va + i * ssz, sw)

    # 5. All C call-site string symbols -> width 1 up through trailing NUL padding
    for nm in sorted(str_syms):
        va = sym_to_va[nm]
        sec, base, sz = sec_of(va)
        raw = secs[sec][2]
        off = va - base
        j = 0
        while off + j < sz and 0x20 <= raw[off + j] < 0x7f:
            j += 1
        while off + j < sz and raw[off + j] == 0:
            j += 1
            if (off + j) % 4 == 0:
                break
        stamp_const(va, j, 1)
        mark_str(va, j)

    # 6. Compiled matching C .rodata string literals (matched against each TU's own .rodata chunk!)
    for sec, va, sz, sn, obj in chunks:
        if "/src/" not in obj or sn != ".rodata":
            continue
        c_rel = obj[len("build/src/"):-2] + ".c"
        c_path = os.path.join(rb, "src", c_rel)
        if not os.path.isfile(c_path):
            continue
        sbase, ssz, sraw = secs[sec]
        chunk_bytes = sraw[va - sbase:va - sbase + sz]
        for lit in extract_c_string_literals(c_path):
            pos = 0
            while True:
                idx = chunk_bytes.find(lit, pos)
                if idx < 0:
                    break
                end = idx + len(lit)
                while end < sz and chunk_bytes[end] == 0 and (end % 4) != 0:
                    end += 1
                stamp_const(va + idx, end - idx, 1)
                mark_str(va + idx, end - idx)
                pos = idx + 1

    # 7. Pointer-table string targets & ASCII strings inside *_data_*.s
    sdata_ranges = [(va, va + sz) for _, va, sz, _, obj in chunks if "/src/" not in obj]
    def in_sdata(addr):
        return any(lo <= addr < hi for lo, hi in sdata_ranges)

    for sec, (base, sz, raw) in secs.items():
        wm = wmap[sec]
        for off in range(0, sz - 3, 4):
            if wm[off] != 4:
                continue
            target = struct.unpack_from(">I", raw, off)[0]
            if not in_sdata(target):
                continue
            tsec, tbase, tsz = sec_of(target)
            if not tsec:
                continue
            traw = secs[tsec][2]
            toff = target - tbase
            j = 0
            ascii_ok = 0
            while toff + j < tsz and j < 512:
                b = traw[toff + j]
                if 0x20 <= b < 0x7f:
                    ascii_ok += 1
                    j += 1
                elif b in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x09, 0x0a, 0x0d, 0x99, 0xa9, 0xae) or 0xc0 <= b <= 0xff:
                    j += 1
                else:
                    break
            if j >= 2 and toff + j < tsz and traw[toff + j] == 0 and ascii_ok * 10 >= j * 7:
                end = j + 1
                while toff + end < tsz and traw[toff + end] == 0 and ((toff + end) % 4) != 0:
                    end += 1
                stamp_const(target, end, 1)
                mark_str(target, end)

    # Restrict blind heuristic ASCII scan to 4-byte-aligned .rodata (< 0x4005c8a8)
    # so IEEE-754 floats in static .data (e.g. 0.35f+15.0f "33Ap\0", 0.95f "?s33",
    # 0.9f "?fff", -2.8f+3.0f "333@@\0") are never misclassified as strings.
    for _, cva, csz, _, obj in chunks:
        if "/src/" in obj:
            continue
        sec, base, sz = sec_of(cva)
        raw = secs[sec][2]
        wm = wmap[sec]
        off0 = (cva - base + 3) & ~3
        off1 = min(cva - base + csz, 0x4005c8a8 - base if sec == ".main.data" else sz)
        k = off0
        while k < off1:
            if wm[k] != 4:
                k += 4
                continue
            j = 0
            while k + j < off1 and 0x20 <= raw[k + j] < 0x7f:
                j += 1
            if j >= 4 and k + j < off1 and raw[k + j] == 0:
                # Reject IEEE-754 float bit patterns like 0x3f666666 ("?fff"), 0x3f733333 ("?s33")
                b0 = raw[k]
                looks_float = (b0 in (0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44) and
                               j <= 8 and raw[k + 2] == raw[k + 3] and raw[k + 2] in (0x33, 0x66, 0x00))
                if not looks_float:
                    end = j + 1
                    while k + end < off1 and raw[k + end] == 0 and ((k + end) % 4) != 0:
                        end += 1
                    if all(wm[k + t] == 4 for t in range(end)):
                        stamp_const(base + k, end, 1)
                        mark_str(base + k, end)
                    k = (k + end + 3) & ~3
                    continue
            k += 4

    # 8. Authoritative BFN static data struct & float tables (stamped AFTER Step 7
    #    heuristic ASCII scan so floats like 0x3e244444 ">$DD" are never misclassified as strings!)
    BFN_STRUCT_OVERRIDES = [
        (0x4004ecf0, "__OSViContext", 2),       # vi[2]
        (0x4004ed80, "OSViMode", 45),           # MpalLan1 + NtscLan1 + PalLan1 + NTSC[14] + PAL[14] + MPAL[14]
        (0x4005e2f0, "BfnFontBankInit", 9),     # 9 font bank init descriptors
        (0x40065480, "BfnLevelConfig", 23),     # k_level_configs[23]
        (0x4006a1ec, "BfnUiScreenCfg", 8),      # k_ui_screen_cfgs[8]
        # UiIconEntry arrays referenced by k_ui_screen_cfgs
        (0x40067b40, "BfnUiIconEntry", 11),
        (0x40067f00, "BfnUiIconEntry", 2),
        (0x40068240, "BfnUiIconEntry", 12),
        (0x40068850, "BfnUiIconEntry", 7),
        (0x40068cc0, "BfnUiIconEntry", 15),
        (0x40069170, "BfnUiIconEntry", 6),
        (0x40069950, "BfnUiIconEntry", 17),
        (0x40069f20, "BfnUiIconEntry", 10),
        # UiAnimTrack arrays (0x1C B each: u8 mode + pad[3] + 6x f32)
        (0x40067cd8, "BfnUiAnimTrack", 12),     # ui_screen_main: g_ui_main_screen_cfg_b
        (0x40067f40, "BfnUiAnimTrack", 3),      # ui_screen_medals: g_medals_screen_cfg_b
        (0x40068440, "BfnUiAnimTrack", 21),     # ui_screen_options: g_options_screen_cfg_d
        (0x40068978, "BfnUiAnimTrack", 8),      # ui_screen_briefing: g_briefing_screen_cfg_d
        (0x40068f48, "BfnUiAnimTrack", 9),      # ui_screen_stats: g_stats_screen_cfg_c
        (0x40069270, "BfnUiAnimTrack", 7),      # ui_screen_controller: g_controller_screen_cfg_c
        (0x40069b88, "BfnUiAnimTrack", 7),      # ui_screen_level_select: g_level_screen_cfg_d
        (0x4006a070, "BfnUiAnimTrack", 1),      # ui_screen_mission_select: g_mission_screen_cfg_b
        # UiTextStyle arrays (0x28 B each: s32 + 4xf32 + RGBA + s32 + 8xu8 + 2xs8 + u16)
        (0x40067e28, "BfnUiTextStyle", 2),      # ui_screen_main: g_ui_main_anim_entries
        (0x40067f94, "BfnUiTextStyle", 12),     # ui_screen_medals: g_medals_screen_data
        (0x4006868c, "BfnUiTextStyle", 10),     # ui_screen_options: g_options_screen_cfg_b
        (0x40068a58, "BfnUiTextStyle", 15),     # ui_screen_briefing: g_briefing_items
        (0x40069044, "BfnUiTextStyle", 7),      # ui_screen_stats: g_stats_info
        (0x40069334, "BfnUiTextStyle", 18),     # ui_screen_controller: g_controller_font_cfg
        (0x40069c4c, "BfnUiTextStyle", 17),     # ui_screen_level_select: g_level_info
        (0x4006a08c, "BfnUiTextStyle", 4),      # ui_screen_mission_select: g_mission_screen_cfg_c
        (0x4006ccbc, "BfnUiTextStyle", 5),      # hud_radar_arrow: g_hud_radar_text_slots (Hangar craft select!)
        (0x4006ad60, "BfnExhaustFlutter", 12),  # k_craft_exhaust_flutter_tbl
        (0x4006af60, "BfnFlareType", 45),       # k_flare_types
        (0x40064d30, "STUDIO_IN_N64", 2),       # k_level_aux_reverb_cfg targets (2x STUDIO_IN_N64)
        (0x4006a330, "STUDIO_IN_N64", 1),       # k_ui_studio_input
        (0x4006a538, "STUDIO_IN_N64", 1),       # g_hangar_studio_input
        (0x4006a738, "STUDIO_IN_N64", 1),       # g_jukebox_seq_id (STUDIO_IN_N64)
        (0x400696dc, "BfnControllerMapEntry", 14), # ui_screen_controller: g_controller_binding_slots
        (0x40069940, "BfnColorRect", 1),        # g_controller_color_table
        (0x40069f08, "BfnColorRect", 1),        # g_level_color_cfg
        (0x4006abc0, "BfnShadowPoly", 2),       # k_shadow_quad_template (2x 0x28 B)
        (0x4006ac4c, "BfnShadowPoly", 4),       # k_shadow_grid_polys (4x 0x28 B)
        # Weapon/actor/script SFX tables (0x4005d5f4..0x4005e2d8)
        (0x4005d5f4, "BfnWeaponSfxEntry", 144), # k_weapon_sfx_table
        (0x4005dcb4, "BfnActorSfxEntry", 60),   # k_actor_sfx_table
        (0x4005e254, "BfnWeaponSfxEntry", 11),  # k_script_sfx_table
        # Craft contrail emitter configs & defs (0x4005a724..0x4005aa3c)
        (0x4005a724, "BfnEmitterCfg", 13),      # k_craft_contrail_cfgs[12] + cheat car
        (0x4005a7b4, "BfnEmitterDef", 10),      # contrail defs group A
        (0x4005a8dc, "BfnEmitterDef", 4),       # contrail defs group B
        (0x4005a95c, "BfnEmitterDef", 8),       # contrail defs group C
        # Firework show events (0x4005b3ec..0x4005b70c)
        (0x4005b3ec, "BfnFireworkShowEvent", 40),
        # Static 3D RspLightSource chains (enabled byte @+0x04 must stay 1B)
        (0x4006989c, "BfnRspLightSource", 2),   # g_controller_light_cfg
        (0x4006a570, "BfnRspLightSource", 2),   # g_passcode_font_cfg
        (0x4006aa64, "BfnRspLightSource", 3),   # g_hud_craft_light
    ]
    for va, tname, cnt in BFN_STRUCT_OVERRIDES:
        ssz, sw = layouts[tname]
        for i in range(cnt):
            stamp(va + i * ssz, sw)

    # Explicit 4B pointer/float/word tables (UiRect f32[4] arrays + opaque float/word tables)
    for va, length in (
        (0x4004c2f0, 0x24),   # 9x .main.text pointers after libultra sinf/cosf f64 table
        (0x4005ccb0, 0x944),  # g_env_lighting_state (floats/words; unsized u8[] extern)
        (0x4005e4a0, 0x24),   # g_font_banks[9] (u32 pointers to FontBankInit[0..8])
        (0x4005e4d0, 0x14),   # k_hob_default_lod_dist_sq (f32[5])
        (0x40064d80, 0x50),   # k_level_aux_reverb_cfg[20] (STUDIO_IN_N64 * pointers)
        (0x400651e4, 0x70),   # k_wingman_voice_line_counts (u32[28])
        (0x4006726c, 0x60),   # 24x f32 immediately following k_craft_secondary_ammo[12]
        (0x40067c48, 0x90),   # ui_screen_main UiRect[9]
        (0x40067f30, 0x10),   # ui_screen_medals UiRect[1]
        (0x40068360, 0xE0),   # ui_screen_options UiRect[14]
        (0x400688f8, 0x80),   # ui_screen_briefing UiRect[8]
        (0x40068e28, 0x120),  # ui_screen_stats UiRect[18]
        (0x40069200, 0x70),   # ui_screen_controller UiRect[7]
        (0x40069ae8, 0xA0),   # ui_screen_level_select UiRect[10]
        (0x4006a010, 0x60),   # ui_screen_mission_select UiRect[6]
        (0x4006a45c, 0x0C),   # g_hangar_offset_b (3x f32; followed by u8 char_widths/char_map!)
        (0x4006ae70, 0x14),   # craft thruster floats
        (0x4006cc58, 0x10),   # k_hud_radar_camera_offset (f32[4])
    ):
        stamp_const(va, length, 4)

    # Explicit 2B UI CoordPair ({s16 x, s16 y}) layer-offset tables & u16-pair tables
    for va, length in (
        (0x40064bd4, 0x11C),  # sound_bank: k_song_group_map (71x {u16 id, u16 group})
        (0x40064fd0, 0x70),   # actor_droideka: k_droideka_anim_clips (7x u16[8])
        (0x40067e78, 0x74),   # ui_screen_main: g_ui_main_layer_cfg_a/b + g_ui_main_layer_state (stops before g_ui_main_screen_index u32 @ 0x40067eec)
        (0x4006881c, 0x20),   # ui_screen_options: g_options_layer_cfg_a/b
        (0x40068cb0, 0x10),   # ui_screen_briefing: g_briefing_layer_cfg
        (0x4006915c, 0x14),   # ui_screen_stats: g_stats_layer_cfg
        (0x4006993c, 0x04),   # ui_screen_controller: g_controller_layer_cfg
        (0x40069ef4, 0x14),   # ui_screen_level_select: g_level_layer_cfg_a/b
        (0x4006a12c, 0x08),   # ui_screen_mission_select: g_mission_layer_cfg
        (0x4006a920, 0x144),  # hud_craft_overlay: k_hud_craft_menu_page_0..3 (MenuItem: u16, s16, s16)
        (0x4006ac10, 0x030),  # k_shadow_quad_verts (6 x s16[4])
    ):
        stamp_const(va, length, 2)

    # Explicit 1B raw byte tables (RGBA color tables + crawl font widths + ASCII char map + strings)
    for va, length in (
        (0x4004b730, 0x0C),   # assert/debug format string ("%s\n%d\n%s\n\0")
        (0x4004ba58, 0x0C),   # default_ch.198 ("mat_default\0")
        (0x4004fdd0, 0x04),   # k_str_opk ("OPK\0")
        (0x40052638, 0x04),   # k_str_crowd_gn1 ("gn1\0")
        (0x400527e0, 0x04),   # actor_control_core: k_actor_ctrl_green_rgba (00 ff 00 ff)
        (0x40056bc0, 0x1390), # ui_credits: full retail credits text + k_str_credits + k_str_medal_sh (extracted from ROM)
        (0x40059ba8, 0x88),   # cutscene: k_level_cutscene_ids (s8[][7])
        (0x4005a620, 0x04),   # craft model name ("npc\0")
        (0x4005a62c, 0x04),   # craft model name ("aat\0")
        (0x4005a78c, 0x18),   # contrail RGBA colors (speed, level3, 4x boost)
        (0x4005ae38, 0x04),   # water_spray_fx: k_water_spray_cyan_rgba (e7 fa ff ff)
        (0x4005d100, 0x04),   # g_env_lighting_state+0x450: RGBA bytes (ff ff ff ff)
        (0x40065300, 0x50),   # terrain_lighting: k_water_tint_by_level[20] (Color32 RGBA)
        (0x40065458, 0x08),   # sky_weather: g_confetti_size_table (WeatherConfettiSize)
        (0x40067ae0, 0x28),   # ui_screen_options/controller: 10x RGBA Color32 block
        (0x400681f4, 0x28),   # ui_screen_medals: g_medals_level_pairs (MedalLevelPair {u8 a, u8 b})
        (0x4006a468, 0xD0),   # g_hangar_char_widths (0x68) + g_hangar_char_map (0x68)
        (0x4006a830, 0x18),   # hud_craft_overlay: k_hud_craft_sprite_offsets (PairS8)
        (0x4006a86c, 0xB4),   # hud_craft_overlay: weapon_offsets + weapon_colors + color_entries + color_lerp + objective_names
        (0x4006ab78, 0x30),   # hud_craft_overlay: k_hud_craft_radar_model (16x RGB u8[3])
        (0x4006c3c0, 0x0C),   # hud_target: k_hud_target_sprite_offsets (Off2u8[])
    ):
        stamp_const(va, length, 1)

    # Explicit BFN 8B tables: libultra sinf/cosf f64[8] Taylor coeffs + osClockRate (u64)
    stamp_const(0x4004c280, 0x40, 8)
    stamp_const(0x4004ec40, 8, 8)
    # BFN g_display_cfg (0x4004c580) & g_default_display_cfg (0x4004cba0): ModeCfg
    if "ModeCfg" in layouts:
        ssz, sw = layouts["ModeCfg"]
        stamp(0x4004c580, sw)
        stamp(0x4004cba0, sw)

    # 8b. Explicit BFN RSP microcode data blobs (must stay BE32-swapped width=4 for RT64 GBI hash)
    # gspF5Indi_Naboo_ucode_data @ 0x4004e8e0 (0xEC B) + msx_hw_ucode_data @ 0x4004e9d0..0x4004ec00
    stamp_const(0x4004e8e0, 0x4004ec00 - 0x4004e8e0, 4)

    # 8c. Lock every 4B-aligned guest function-pointer word (outside verified ASCII
    #     string spans) to width=4 so unsized arrays or structs can never smear over
    #     function-pointer or jump tables, and enforce a build-time assertion below.
    fn_locked = 0
    for sec in (".main.data", ".ovl.data"):
        base, sz, raw = secs[sec]
        wm = wmap[sec]
        sm = str_mask[sec]
        for off in range(0, sz - 3, 4):
            if any(sm[off + k] for k in range(4)):
                continue
            wval = struct.unpack_from(">I", raw, off)[0]
            if wval in fn_vas and any(wm[off + k] != 4 for k in range(4)):
                stamp_const(base + off, 4, 4)
                fn_locked += 1
    if fn_locked:
        print(f"gen_data_layout: locked {fn_locked} guest fnptr words to width=4", file=sys.stderr)

    # 9. Validate alignment & run-length encode spans cleanly
    spans = []
    stats = {1: 0, 2: 0, 4: 0, 8: 0}
    for sec in (".main.data", ".ovl.data"):
        base, sz, _ = secs[sec]
        wm = wmap[sec]
        i = 0
        while i < sz:
            w = wm[i]
            j = i + 1
            while j < sz and wm[j] == w:
                j += 1
            length = j - i
            va = base + i
            if w > 1:
                lead = (w - (va % w)) % w
                if lead > length:
                    lead = length
                if lead:
                    spans.append((va, lead, 1))
                    stats[1] += lead
                rem_len = length - lead
                aligned = (rem_len // w) * w
                if aligned:
                    spans.append((va + lead, aligned, w))
                    stats[w] += aligned
                tail = rem_len - aligned
                if tail:
                    spans.append((va + lead + aligned, tail, 1))
                    stats[1] += tail
            else:
                spans.append((va, length, 1))
                stats[1] += length
            i = j

    merged = []
    for va, length, w in spans:
        if merged and merged[-1][0] + merged[-1][1] == va and merged[-1][2] == w:
            merged[-1] = (merged[-1][0], merged[-1][1] + length, w)
        else:
            merged.append((va, length, w))

    for va, length, w in merged:
        assert w == 1 or (va % w == 0 and length % w == 0), (
            f"Misaligned span 0x{va:08x} len=0x{length:x} w={w}"
        )

    # Build-time invariant: zero non-string guest fnptr words may fall inside an elem != 4 span.
    bad_fnptrs = []
    for sec in (".main.data", ".ovl.data"):
        base, sz, raw = secs[sec]
        wm = wmap[sec]
        sm = str_mask[sec]
        for off in range(0, sz - 3, 4):
            if any(sm[off + k] for k in range(4)):
                continue
            wval = struct.unpack_from(">I", raw, off)[0]
            if wval in fn_vas and any(wm[off + k] != 4 for k in range(4)):
                bad_fnptrs.append((sec, base + off, wval, wm[off]))
    assert not bad_fnptrs, f"Guest fnptr words in elem != 4 span: {bad_fnptrs[:10]}"

    with open(a.out, "w") as f:
        f.write("/* GENERATED by tools/gen_data_layout.py — do not edit by hand.\n")
        f.write(" * Compiler-verified typed endianness spans for BFN .main.data + .ovl.data.\n")
        f.write(f" * Spans: {len(merged)} | bytes by width: 1B={stats[1]}, 2B={stats[2]}, 4B={stats[4]}, 8B={stats[8]} */\n")
        f.write("#include <stdint.h>\n")
        f.write("#include <stddef.h>\n\n")
        f.write("typedef struct {\n")
        f.write("    uint32_t va;\n")
        f.write("    uint32_t size;\n")
        f.write("    uint8_t  width; /* 1=raw bytes/strings, 2=bswap16, 4=bswap32, 8=bswap64 */\n")
        f.write("} pc_data_span_t;\n\n")
        f.write("const pc_data_span_t g_pc_data_layout[] = {\n")
        for va, length, w in merged:
            f.write(f"    {{ 0x{va:08x}u, 0x{length:05x}u, {w}u }},\n")
        f.write("};\n")
        f.write("const size_t g_pc_data_layout_count = sizeof(g_pc_data_layout) / sizeof(g_pc_data_layout[0]);\n")

    print(
        f"gen_data_layout: emitted {len(merged)} typed spans -> {a.out}\n"
        f"  bytes by width: 1B={stats[1]} B, 2B={stats[2]} B, 4B={stats[4]} B, 8B={stats[8]} B "
        f"(total={sum(stats.values())} B)",
        file=sys.stderr,
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
