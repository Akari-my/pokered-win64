#!/usr/bin/env bash
# Build completo: ROM Pokemon Rosso -> eseguibile nativo Windows (pokered.exe).
#
# Prerequisiti: Git Bash, Python 3, pip (ziglang, cmake), ninja, git, curl.
#   pip install ziglang cmake
#
# Uso:
#   ./build.sh                 # build completo
#   ./build.sh --skip-rom      # riusa pokered.gbc gia' presente
#
# Output: dist/pokered.exe + dist/roms/pokered.gb

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
POKERED="${POKERED_SRC:-$ROOT/../pokered-master}"
VENDOR="$ROOT/vendor"
BUILD="$VENDOR/gbrecomp/build"
DIST="$ROOT/dist"
SKIP_ROM=0

for arg in "$@"; do
    case "$arg" in
        --skip-rom) SKIP_ROM=1 ;;
        *) echo "Argomento sconosciuto: $arg" >&2; exit 1 ;;
    esac
done

log() { printf '\n=== %s\n' "$*"; }
die() { printf 'ERRORE: %s\n' "$*" >&2; exit 1; }

# ---------------------------------------------------------------- prerequisiti
log "Verifica prerequisiti"
command -v git >/dev/null || die "git non trovato"
command -v python >/dev/null || die "python non trovato"
command -v ninja >/dev/null || die "ninja non trovato"

ZIG_EXE="$(python -c "import ziglang,os;print(os.path.join(os.path.dirname(ziglang.__file__),'zig.exe'))" 2>/dev/null || true)"
[ -n "$ZIG_EXE" ] && [ -f "$ZIG_EXE" ] || die "ziglang non installato: pip install ziglang"
export ZIG_EXE
echo "zig:   $ZIG_EXE"

CMAKE_EXE="$(python -c "import cmake,os;print(os.path.join(os.path.dirname(cmake.__file__),'data','bin','cmake.exe'))" 2>/dev/null || true)"
[ -n "$CMAKE_EXE" ] && [ -f "$CMAKE_EXE" ] || CMAKE_EXE="$(command -v cmake || true)"
[ -n "$CMAKE_EXE" ] || die "cmake non trovato: pip install cmake"
echo "cmake: $CMAKE_EXE"

[ -d "$POKERED" ] || die "sorgenti pokered non trovati in $POKERED (usa POKERED_SRC=...)"

mkdir -p "$VENDOR"

# --------------------------------------------------------------------- rgbds
log "RGBDS 1.0.4"
if [ ! -x "$POKERED/tools/rgbds/rgbasm.exe" ]; then
    mkdir -p "$POKERED/tools/rgbds"
    curl -sSL -o "$VENDOR/rgbds.zip" \
        https://github.com/gbdev/rgbds/releases/download/v1.0.4/rgbds-win64.zip
    ( cd "$POKERED/tools/rgbds" && unzip -oq "$VENDOR/rgbds.zip" )
fi
"$POKERED/tools/rgbds/rgbasm.exe" -V

# --------------------------------------------------------- strumenti del repo
log "Compilazione strumenti pokered (gfx, pkmncompress, make_patch, scan_includes)"
for t in gfx make_patch pkmncompress scan_includes; do
    "$ZIG_EXE" cc -O2 -o "$POKERED/tools/$t.exe" "$POKERED/tools/$t.c"
done

# ----------------------------------------------------------------------- ROM
if [ "$SKIP_ROM" -eq 0 ]; then
    log "Build ROM (seriale: il Makefile non traccia le dipendenze INCBIN)"
    ( cd "$POKERED" && make RGBDS=tools/rgbds/ -j1 )
fi
[ -f "$POKERED/pokered.gbc" ] || die "pokered.gbc non prodotto"

log "Verifica SHA-1 della ROM"
( cd "$POKERED" && sha1sum pokered.gbc )
grep -q "$(sha1sum "$POKERED/pokered.gbc" | cut -d' ' -f1)" "$POKERED/roms.sha1" \
    || die "SHA-1 della ROM non corrisponde a roms.sha1"

# --------------------------------------------------------------------- SDL2
log "SDL2 2.30.9 (statico)"
if [ ! -d "$VENDOR/SDL2-2.30.9" ]; then
    curl -sSL -o "$VENDOR/sdl2.tar.gz" \
        https://github.com/libsdl-org/SDL/releases/download/release-2.30.9/SDL2-devel-2.30.9-mingw.tar.gz
    tar xzf "$VENDOR/sdl2.tar.gz" -C "$VENDOR"
fi

# ------------------------------------------------------- stub libcurl statico
log "Stub libcurl"
"$ZIG_EXE" cc -O2 -I"$ROOT/src/curlstub/include" -c "$ROOT/src/curlstub/curlstub.c" \
    -o "$VENDOR/curlstub.o"
"$ZIG_EXE" ar rcs "$VENDOR/libcurl.a" "$VENDOR/curlstub.o"

# ------------------------------------------------------- sorgenti ri-compilati
log "Sorgenti static recompilation"
if [ ! -d "$VENDOR/gbrecomp" ]; then
    git clone --depth 1 https://github.com/GB-Recomp/pokered.git "$VENDOR/gbrecomp"
fi

# ------------------------------------------------------------ correzioni Win32
log "Applicazione correzioni Windows"
rm -rf "$BUILD"
mkdir -p "$BUILD"
CC_WRAP="$ROOT/tools/zigcc.cmd"
CXX_WRAP="$ROOT/tools/zigcxx.cmd"

# Prima configurazione: scarica il runtime, poi lo correggiamo e riconfiguriamo.
CC="$CC_WRAP" CXX="$CXX_WRAP" "$CMAKE_EXE" -S "$VENDOR/gbrecomp" -B "$BUILD" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_MAKE_PROGRAM="$(command -v ninja)" \
    -DCURL_LIBRARY="$VENDOR/libcurl.a" \
    -DCURL_INCLUDE_DIR="$ROOT/src/curlstub/include" \
    -DSDL2_DIR="$VENDOR/SDL2-2.30.9/x86_64-w64-mingw32/lib/cmake/SDL2" \
    >/dev/null 2>&1 || true

RUNTIME="$BUILD/_deps/gb_recompiled-src/runtime"
[ -d "$RUNTIME" ] || die "runtime non scaricato in $RUNTIME"

python "$ROOT/scripts/apply_windows_fixes.py" \
    --runtime-dir "$RUNTIME" \
    --cart-dir "$VENDOR/gbrecomp" \
    --repo-root "$ROOT"

log "Configurazione CMake definitiva"
CC="$CC_WRAP" CXX="$CXX_WRAP" "$CMAKE_EXE" -S "$VENDOR/gbrecomp" -B "$BUILD" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_MAKE_PROGRAM="$(command -v ninja)" \
    -DCMAKE_C_FLAGS="-I$ROOT/src -include $ROOT/src/win_compat.h" \
    -DCMAKE_CXX_FLAGS="-I$ROOT/src -include $ROOT/src/win_compat.h" \
    -DCURL_LIBRARY="$VENDOR/libcurl.a" \
    -DCURL_INCLUDE_DIR="$ROOT/src/curlstub/include" \
    -DSDL2_DIR="$VENDOR/SDL2-2.30.9/x86_64-w64-mingw32/lib/cmake/SDL2"

log "Compilazione"
ninja -C "$BUILD"

# ---------------------------------------------------------------------- dist
log "Preparazione dist/"
rm -rf "$DIST"
mkdir -p "$DIST/roms"
cp "$BUILD/pokered.exe" "$DIST/pokered.exe"
cp "$POKERED/pokered.gbc" "$DIST/roms/pokered.gb"

log "Fatto"
ls -l "$DIST" "$DIST/roms"
echo
echo "Avvia con: $DIST/pokered.exe"
