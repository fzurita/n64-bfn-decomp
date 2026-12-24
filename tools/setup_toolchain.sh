#!/usr/bin/env bash
# setup_toolchain.sh — Reproducible installer for all four authentic N64
# compilers used by n64-bfn-decomp:
#
#   1. FSF GCC 2.95.1 (host-ported via tools/compiler_patches/gcc2951_w32/)
#      Compiles all 160 engine, game overlay, audio runtime, and libjpeg TUs
#      (122 with -mcpu=4300, 38 with -mcpu=r4000).
#   2. IDO 5.3 static recompilation (Emill/ido-static-recomp release)
#      Compiles all 94 libultra TUs.
#   3. KMC GCC 2.7.2 (decompals/mips-gcc-2.7.2 v0.2 release)
#      Compiles all 8 zlib TUs.
#   4. GCC 2.8.1 (pmret/gcc-papermario mips-nintendo-nu64 release)
#      Compiles the GSM audio decoder TU (overlay/audio/gsm_audio_decode.c).
#
# Usage:
#   bash tools/setup_toolchain.sh [INSTALL_DIR] [JOBS]
#   Default INSTALL_DIR: ${BFN_TOOLCHAIN_DIR:-<repo>/.toolchain}
#   Default JOBS:        3
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
INSTALL_DIR="${1:-${BFN_TOOLCHAIN_DIR:-${IJIM_TOOLCHAIN_DIR:-$REPO_ROOT/.toolchain}}}"
JOBS="${2:-3}"

GCC2951_TARBALL_URL="https://ftp.gnu.org/gnu/gcc/gcc-2.95.1/gcc-core-2.95.1.tar.gz"
GCC2951_TARBALL_MIRROR="https://ftpmirror.gnu.org/gnu/gcc/gcc-2.95.1/gcc-core-2.95.1.tar.gz"
GCC2951_MD5="0d07c1f539061bd2d63e748dbf74c119"
GCC2951_PATCH="$SCRIPT_DIR/compiler_patches/gcc2951_w32/gcc-2.95.1-w32.patch"

IDO53_URL="https://github.com/Emill/ido-static-recomp/releases/download/per-function/ido-5.3-recomp-ubuntu-latest.tar.gz"
IDO53_MD5="66f05cfeae14ce0825aba9d1b0d7921b"

KMC_URL="https://github.com/decompals/mips-gcc-2.7.2/releases/download/v0.2/gcc-2.7.2-linux.tar.gz"
GCC281_URL="https://github.com/pmret/gcc-papermario/releases/download/master/linux.tar.gz"

WORK="$(mktemp -d "${TMPDIR:-/tmp}/bfn-toolchain.XXXXXX")"
trap 'rm -rf "$WORK"' EXIT

mkdir -p "$INSTALL_DIR"/{gcc2951_w32,ido53,kmc,gcc2.8.1pm}

fetch() {
    local url="$1" out="$2" fallback="${3:-}"
    if ! curl -fsSL --retry 3 -o "$out" "$url"; then
        if [ -n "$fallback" ]; then
            curl -fsSL --retry 3 -o "$out" "$fallback"
        else
            return 1
        fi
    fi
}

verify_md5() {
    local file="$1" expected="$2"
    local got
    got="$(md5sum "$file" | awk '{print $1}')"
    if [ "$got" != "$expected" ]; then
        echo "ERROR: MD5 mismatch for $file: got $got, expected $expected" >&2
        exit 1
    fi
}

echo "=== [1/4] Building FSF GCC 2.95.1 (mips-elf, pure Win32 host-port patch) ==="
if [ ! -x "$INSTALL_DIR/gcc2951_w32/cc1" ]; then
    fetch "$GCC2951_TARBALL_URL" "$WORK/gcc-core-2.95.1.tar.gz" "$GCC2951_TARBALL_MIRROR"
    verify_md5 "$WORK/gcc-core-2.95.1.tar.gz" "$GCC2951_MD5"
    mkdir -p "$WORK/gcc_src" "$WORK/gcc_build"
    tar -xzf "$WORK/gcc-core-2.95.1.tar.gz" -C "$WORK/gcc_src"
    patch -d "$WORK/gcc_src" -p1 < "$GCC2951_PATCH"

    HOST_CFLAGS="-std=gnu89 -fcommon -fwrapv -fno-strict-aliasing \
        -Wno-error=implicit-int -Wno-error=implicit-function-declaration \
        -Wno-error=int-conversion -Wno-error=return-mismatch \
        -Wno-error=incompatible-pointer-types -Wno-error=builtin-declaration-mismatch"

    (
        cd "$WORK/gcc_build"
        CFLAGS="$HOST_CFLAGS" "$WORK/gcc_src/gcc-2.95.1/configure" \
            --target=mips-elf \
            --build=i386-pc-linux-gnu \
            --host=i386-pc-linux-gnu \
            --enable-languages=c \
            --disable-nls
        make -C libiberty -j"$JOBS" "CFLAGS=-g -O2 $HOST_CFLAGS"
        make -C gcc cc1 -j"$JOBS" "CFLAGS=-g -O2 $HOST_CFLAGS"
    )
    cp "$WORK/gcc_build/gcc/cc1" "$INSTALL_DIR/gcc2951_w32/cc1"
    chmod +x "$INSTALL_DIR/gcc2951_w32/cc1"
fi
echo "  -> $INSTALL_DIR/gcc2951_w32/cc1"

echo "=== [2/4] Installing SGI IDO 5.3 static recompilation ==="
if [ ! -x "$INSTALL_DIR/ido53/cc" ]; then
    fetch "$IDO53_URL" "$WORK/ido-5.3.tar.gz"
    verify_md5 "$WORK/ido-5.3.tar.gz" "$IDO53_MD5"
    tar -xzf "$WORK/ido-5.3.tar.gz" -C "$INSTALL_DIR/ido53"
fi
echo "  -> $INSTALL_DIR/ido53/cc"

echo "=== [3/4] Installing KMC GCC 2.7.2 ==="
if [ ! -x "$INSTALL_DIR/kmc/cc1" ]; then
    fetch "$KMC_URL" "$WORK/kmc.tar.gz"
    tar -xzf "$WORK/kmc.tar.gz" -C "$INSTALL_DIR/kmc"
    chmod +x "$INSTALL_DIR/kmc/cc1"
fi
echo "  -> $INSTALL_DIR/kmc/cc1"

echo "=== [4/4] Installing GCC 2.8.1 (mips-nintendo-nu64) ==="
if [ ! -x "$INSTALL_DIR/gcc2.8.1pm/cc1" ]; then
    fetch "$GCC281_URL" "$WORK/gcc281.tar.gz"
    tar -xzf "$WORK/gcc281.tar.gz" -C "$INSTALL_DIR/gcc2.8.1pm"
    chmod +x "$INSTALL_DIR/gcc2.8.1pm/cc1"
fi
echo "  -> $INSTALL_DIR/gcc2.8.1pm/cc1"

echo "=== Verifying compiler binaries ==="
echo 'int x;' | "$INSTALL_DIR/gcc2951_w32/cc1" -quiet -version -o /dev/null 2>&1 || true
echo 'int x;' | "$INSTALL_DIR/kmc/cc1" -quiet -version -o /dev/null 2>&1 || true
echo 'int x;' | "$INSTALL_DIR/gcc2.8.1pm/cc1" -quiet -version -o /dev/null 2>&1 || true
test -x "$INSTALL_DIR/ido53/cc" && echo "IDO 5.3 cc ready"

echo "TOOLCHAIN READY: $INSTALL_DIR"
