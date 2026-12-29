#!/usr/bin/env python3
"""Token-aware C decompilation code-quality and naming auditor.

The auditor intentionally separates *findings* from *remediation*.  In
particular, numeric switch labels and short local names are inventory items,
not proof that a name should be changed.  Comments and literals are removed
before pattern matching so examples in documentation cannot create findings.

Examples:
  python3 tools/matching_kit/decomp_audit.py decomp/src --json
  python3 tools/matching_kit/decomp_audit.py decomp/include --json --details
  python3 tools/matching_kit/decomp_audit.py decomp/src --report /tmp/audit.json
"""

import argparse
import bisect
import glob
import json
import os
import re


PATTERNS = {
    # Keep this expression broad: undefined3 was missed by the old [1248]? regex.
    "undefined_types": re.compile(r"\bundefined[0-9]*\b"),
    "pad_field_access": re.compile(r"(?:->|\.)pad_[0-9a-fA-F]+\b"),
    "goto_block_n": re.compile(r"\bgoto\s+block_\d+\b"),
    "untyped_ptr_index": re.compile(r"\*\s*\(\s*[A-Za-z_]\w*\s*\*\s*\)\s*\([^)]*\+\s*0x[0-9a-fA-F]+"),
    "tbaa_field_cast": re.compile(r"\*\s*\(\s*[A-Za-z_]\w*\s*\*\s*\)\s*&\s*[A-Za-z_]\w*(?:->|\.)[A-Za-z_]\w*"),
    "midfile_externs": re.compile(r"^[ \t]+extern\s+", re.M),
}

# This is a lexer, rather than a collection of regular expressions over raw
# source.  It handles comments, escaped quotes, character literals, and
# preprocessor tokens without treating their contents as C identifiers.
TOKEN_RE = re.compile(
    r"(?P<comment>//[^\n]*|/\*[\s\S]*?\*/)"
    r"|(?P<string>\"(?:\\.|[^\"\\])*\")"
    r"|(?P<char>'(?:\\.|[^'\\])*')"
    r"|(?P<number>0[xX][0-9A-Fa-f]+|(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?)[uUlLfF]*"
    r"|(?P<ident>[A-Za-z_][A-Za-z0-9_]*)"
    r"|(?P<space>\s+)"
    r"|(?P<punct>.)",
    re.S | re.X,
)

RAW_INT_RE = re.compile(r"^-?(?:0[xX][0-9A-Fa-f]+|[0-9]+)[uUlL]*$")
CHAR_LIT_RE = re.compile(r"^'(?:\\.|[^'\\])*'")
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
GENERIC_TYPEDEF_RE = re.compile(
    r"^(?:undefined[0-9]*|int3|uint3|pointer|string|code|"
    r"Unk[0-9A-Za-z_]*|M2cAuto[0-9A-Za-z_]*)$"
)
ADDR_GLOBAL_RE = re.compile(r"^g_ovl_[0-9A-Fa-f]{8}(?:_[A-Za-z0-9]+)*$")
ADDR_LEGACY_RE = re.compile(r"^(?:D|func|g_ro)_[0-9A-Fa-f]{8}$")
ADDR_HELPER_RE = re.compile(r"^.+_(?:410|400)[0-9A-Fa-f]{5}$")
ADDR_LABEL_RE = re.compile(r"^do_[0-9A-Fa-f]{5,8}$")
ADDR_TYPE_RE = re.compile(r"^Radar(?:400|410)[0-9A-Fa-f]{5,}$")


def sanitize_source(text, keep_chars=False, keep_strings=False):
    """Blank comments and optionally literals while preserving offsets/lines."""
    out = list(text)
    for match in TOKEN_RE.finditer(text):
        kind = match.lastgroup
        remove = kind == "comment"
        remove = remove or (kind == "string" and not keep_strings)
        remove = remove or (kind == "char" and not keep_chars)
        if not remove:
            continue
        for i in range(match.start(), match.end()):
            if out[i] != "\n":
                out[i] = " "
    return "".join(out)


def strip_comments(text):
    """Compatibility wrapper used by older matching-kit callers."""
    return sanitize_source(text, keep_chars=True, keep_strings=True)


def _line_starts(text):
    starts = [0]
    starts.extend(i + 1 for i, c in enumerate(text) if c == "\n")
    return starts


def _line_at(starts, pos):
    return bisect.bisect_right(starts, pos)


def lex_source(text, keep_chars=False):
    """Return (kind, value, offset) tokens, excluding comments/strings/space."""
    tokens = []
    for match in TOKEN_RE.finditer(text):
        kind = match.lastgroup
        if kind in ("comment", "string", "space"):
            continue
        if kind == "char" and not keep_chars:
            continue
        tokens.append((kind, match.group(0), match.start()))
    return tokens


def _case_rows(path, rel, text):
    """Extract switch labels with balanced delimiter and ternary handling."""
    tokens = lex_source(text, keep_chars=True)
    starts = _line_starts(text)
    rows = []
    i = 0
    while i < len(tokens):
        kind, value, offset = tokens[i]
        if kind != "ident" or value != "case":
            i += 1
            continue
        j = i + 1
        parts = []
        par = br = cr = 0
        ternary = 0
        while j < len(tokens):
            k, v, _ = tokens[j]
            if k == "punct":
                if v == "(":
                    par += 1
                elif v == ")":
                    par = max(0, par - 1)
                elif v == "[":
                    br += 1
                elif v == "]":
                    br = max(0, br - 1)
                elif v == "{":
                    cr += 1
                elif v == "}":
                    cr = max(0, cr - 1)
                elif v == "?" and par == 0 and br == 0 and cr == 0:
                    ternary += 1
                elif v == ":" and par == 0 and br == 0 and cr == 0:
                    if ternary:
                        ternary -= 1
                    else:
                        break
            parts.append((k, v))
            j += 1
        compact = "".join(v for _, v in parts)
        expr = " ".join(v for _, v in parts).strip()
        if len(parts) == 1 and parts[0][0] == "char":
            category = "char"
        elif RAW_INT_RE.fullmatch(compact):
            category = "raw_int"
        elif len(parts) == 1 and parts[0][0] == "ident":
            category = "identifier"
        else:
            category = "expression"
        rows.append({
            "file": rel,
            "line": _line_at(starts, offset),
            "expr": expr,
            "category": category,
        })
        i = j + 1 if j < len(tokens) else len(tokens)
    return rows


def _typedef_rows(rel, text):
    """Find plain and tagged typedef aliases without invoking a C parser.

    This is deliberately a declaration scanner, not a semantic type checker.
    The alias is the last identifier in the typedef declarator; this covers the
    legacy plain aliases and the usual ``typedef struct { ... } Name;`` form.
    """
    tokens = lex_source(text)
    starts = _line_starts(text)
    rows = []
    i = 0
    while i < len(tokens):
        if tokens[i][0] != "ident" or tokens[i][1] != "typedef":
            i += 1
            continue
        j = i + 1
        par = br = cr = 0
        ids = []
        while j < len(tokens):
            kind, value, offset = tokens[j]
            if kind == "punct":
                if value == "(":
                    par += 1
                elif value == ")":
                    par = max(0, par - 1)
                elif value == "[":
                    br += 1
                elif value == "]":
                    br = max(0, br - 1)
                elif value == "{":
                    cr += 1
                elif value == "}":
                    cr = max(0, cr - 1)
                elif value == ";" and par == 0 and br == 0 and cr == 0:
                    break
            if kind == "ident":
                ids.append((value, offset))
            j += 1
        if ids:
            name, name_offset = ids[-1]
            rows.append({
                "file": rel,
                "line": _line_at(starts, tokens[i][2]),
                "alias": name,
                "generic": bool(GENERIC_TYPEDEF_RE.fullmatch(name)),
            })
        i = j + 1 if j < len(tokens) else len(tokens)
    return rows


def _address_rows(rel, text):
    """Return address-derived identifier candidates, excluding literals/comments."""
    rows = []
    starts = _line_starts(text)
    for kind, name, offset in lex_source(text):
        if kind != "ident":
            continue
        category = None
        if ADDR_GLOBAL_RE.fullmatch(name):
            category = "overlay_global"
        elif ADDR_LEGACY_RE.fullmatch(name):
            category = "legacy_symbol"
        elif ADDR_LABEL_RE.fullmatch(name):
            category = "label"
        elif ADDR_HELPER_RE.fullmatch(name):
            category = "helper"
        elif ADDR_TYPE_RE.fullmatch(name):
            category = "type"
        if category:
            rows.append({
                "file": rel,
                "line": _line_at(starts, offset),
                "name": name,
                "category": category,
            })
    return rows


def _source_files(root):
    files = []
    for suffix in ("*.c", "*.h"):
        files.extend(glob.glob(os.path.join(root, "**", suffix), recursive=True))
    return sorted(set(files))


def audit_tree(root, details=False):
    c_files = _source_files(root)
    counts = {k: 0 for k in PATTERNS}
    switches = {"cases_total": 0, "cases_raw_int": 0, "cases_named": 0, "cases_char": 0, "cases_expression": 0}
    top_files = {k: {} for k in PATTERNS}
    case_details = []
    typedef_details = []
    address_details = []
    naming_counts = {
        "generic_typedef_aliases": 0,
        "address_based_identifiers": 0,
        "address_based_identifier_files": 0,
    }
    address_files = set()

    for path in c_files:
        rel = os.path.relpath(path, root)
        text = open(path, "r", errors="replace").read()
        clean = sanitize_source(text)
        for name, rx in PATTERNS.items():
            hits = len(rx.findall(clean))
            if hits:
                counts[name] += hits
                top_files[name][rel] = hits
        rows = _case_rows(path, rel, text)
        case_details.extend(rows)
        for row in rows:
            category = row["category"]
            if category == "raw_int":
                switches["cases_raw_int"] += 1
            elif category == "identifier":
                switches["cases_named"] += 1
            elif category == "char":
                switches["cases_char"] += 1
            else:
                switches["cases_expression"] += 1
            switches["cases_total"] += 1
        trows = _typedef_rows(rel, text)
        typedef_details.extend(trows)
        naming_counts["generic_typedef_aliases"] += sum(1 for row in trows if row["generic"])
        arows = _address_rows(rel, text)
        address_details.extend(arows)
        if arows:
            address_files.add(rel)
        naming_counts["address_based_identifiers"] += len(arows)

    naming_counts["address_based_identifier_files"] = len(address_files)
    result = {
        "files_scanned": len(c_files),
        "patterns": counts,
        "switches": switches,
        "naming": naming_counts,
        "top_files": {k: sorted(v.items(), key=lambda x: -x[1])[:5] for k, v in top_files.items()},
    }
    if details:
        result["details"] = {
            "cases": case_details,
            "typedefs": typedef_details,
            "address_identifiers": address_details,
        }
    return result


def main():
    ap = argparse.ArgumentParser(description="Token-aware C decompilation code-quality & naming auditor")
    ap.add_argument("dir", help="Root directory of C sources/headers to audit")
    ap.add_argument("--json", action="store_true", help="Print JSON summary")
    ap.add_argument("--details", action="store_true", help="Include case/typedef/address details in JSON")
    ap.add_argument("--report", help="Write the complete JSON report to this path")
    args = ap.parse_args()

    res = audit_tree(args.dir, details=bool(args.details or args.report))
    if args.report:
        with open(args.report, "w") as out:
            json.dump(res, out, indent=2)
    if args.json:
        print(json.dumps(res, indent=2))
        return
    if args.report and not args.json:
        print(f"Wrote {args.report}")
        return

    print(f"Scanned {res['files_scanned']} C/H files under {args.dir}:")
    print("  Switch cases :", res["switches"])
    print("  Naming       :", res["naming"])
    for k, v in res["patterns"].items():
        print(f"  {k:20s}: {v}")


if __name__ == "__main__":
    main()
