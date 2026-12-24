#!/usr/bin/env python3
"""lvlfs_toc — Independent offline parser for the BFN64 "data" volume.

Container facts (BE = big-endian):
  * archive volume base (file offset) : 0x149720   ("data" volume)
  * TOC blob (file offset)            : 0x1FB3CD8
  * TOC length                        : 0x8600 = 1072 records x 0x20
  * Vol2 ("dbg_data") base            : 0x1FBC2D8 (TOC at 0x1FBCA08, 1 record: dbg_font)
  * record layout (0x20 bytes):
      +0x00 u32 comp_off   (relative to archive base)
      +0x04 u32 raw_size   (uncompressed member size)
      +0x08 u32 comp_size  (0xFFFFFFFF => STORED-RAW, bytes stored verbatim)
      +0x0c u8  flags      (bit7 = directory)
      +0x0e u16 span_raw   (LF_SPAN = span_raw >> 5; entries incl. self)
      +0x10 char[16] name  (NUL-terminated, engine caps at 16)
"""
ARCHIVE_BASE = 0x149720
TOC_OFF = 0x1FB3CD8
TOC_LEN = 0x8600
VOL2_BASE = 0x1FBC2D8
REC = 0x20
STORED_RAW = 0xFFFFFFFF
IMAGE_SIZE = 33554432


def be32(b, o):
    return (b[o] << 24) | (b[o + 1] << 16) | (b[o + 2] << 8) | b[o + 3]


def be16(b, o):
    return (b[o] << 8) | b[o + 1]


class TocError(Exception):
    pass


def load_toc(rom_bytes):
    if len(rom_bytes) < TOC_OFF + TOC_LEN:
        raise TocError("ROM too small to contain TOC")
    blob = rom_bytes[TOC_OFF : TOC_OFF + TOC_LEN]
    r0 = blob[0:REC]
    if r0[0x10:0x16] != b"slevel":
        raise TocError(f"TOC sanity failed: record 0 is {r0[0x10:0x20]!r}, expected 'slevel'")
    return blob


def parse_records(blob):
    """Flat record list (dicts) for all records."""
    recs = []
    for i in range(len(blob) // REC):
        r = blob[i * REC : (i + 1) * REC]
        flags = r[0x0C]
        span = be16(r, 0x0E) >> 5
        name = r[0x10:0x20].split(b"\x00")[0].decode("ascii", "replace")
        recs.append({
            "idx": i,
            "name": name,
            "dir": bool(flags & 0x80),
            "flags": flags,
            "span": span,
            "comp_off": be32(r, 0x00),
            "raw_size": be32(r, 0x04),
            "comp_size": be32(r, 0x08),
        })
    return recs


def enumerate_tree(recs):
    """Assign full paths by descending the span tree. Returns (leaves, dirs)."""
    leaves, dirs = [], []

    def walk(start, n, prefix):
        i = 0
        while i < n:
            r = recs[start + i]
            path = prefix + r["name"]
            if r["dir"]:
                span = r["span"] if r["span"] else 1
                if span < 1 or i + span > n:
                    raise TocError(
                        f"dir {path!r} span {span} overruns band at idx {start + i} (band n={n})"
                    )
                dirs.append({"path": path, **{k: r[k] for k in ("idx", "flags", "span")}})
                walk(start + i + 1, span - 1, path + "/")
                i += span
            else:
                kind = "STORED-RAW" if r["comp_size"] == STORED_RAW else "DEFLATE"
                stored_len = r["raw_size"] if r["comp_size"] == STORED_RAW else r["comp_size"]
                leaves.append({
                    "path": path,
                    "idx": r["idx"],
                    "kind": kind,
                    "comp_off": r["comp_off"],
                    "raw_size": r["raw_size"],
                    "comp_size": r["comp_size"],
                    "stored_len": stored_len,
                    "abs_off": ARCHIVE_BASE + r["comp_off"],
                })
                i += 1

    walk(0, len(recs), "")
    return leaves, dirs
