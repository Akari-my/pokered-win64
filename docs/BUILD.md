# Detailed build

The full chain, from assembly source to native executable.

## Prerequisites

| Tool | Version | Notes |
|---|---|---|
| Git Bash | — | POSIX shell on Windows |
| Python | 3.10+ | with `pip` |
| ziglang | 0.17.x | `pip install ziglang` — C/C++ compiler |
| cmake | 3.16+ | `pip install cmake` |
| ninja | 1.11+ | `pip install ninja` or a standalone binary |
| git, curl, unzip, tar | — | already present in Git Bash |

The `gcc` and `cmake` shipped by some environments (for example the shims in
`~/.cargo/bin`) are incomplete: `gcc` fails with `cannot execute 'cc1'` and
`cmake` with `Could not find CMAKE_ROOT`. This is why the build uses Zig and the
pip-installed cmake.

## Running

```bash
./build.sh
```

Or, if the ROM has already been assembled:

```bash
./build.sh --skip-rom
```

To use a different pokered checkout:

```bash
POKERED_SRC=/path/to/pokered ./build.sh
```

## Stages

### 1. RGBDS 1.0.4

Downloaded from `gbdev/rgbds` into the pokered checkout's `tools/rgbds/`. It
provides `rgbasm`, `rgblink`, `rgbfix`, `rgbgfx`.

### 2. Repository tools

`tools/gfx.c`, `pkmncompress.c`, `make_patch.c`, `scan_includes.c` compiled with
`zig cc`. Without them the Makefile fails with
`tools/scan_includes: not found`.

### 3. ROM

```bash
make RGBDS=tools/rgbds/ -j1
```

**`-j1` is mandatory.** The pokered Makefile does not declare `INCBIN`
dependencies, so with `-j4` `rgbasm` starts before `rgbgfx` has produced the
`.2bpp` files and the build dies with hundreds of
`Error opening INCBIN file ... No such file or directory` errors.

The resulting ROM is verified against `roms.sha1`:

```
ea9bcae617fdf159b045185467ae58b2e4a48b9a  pokered.gbc
```

### 4. Static SDL2

`SDL2-devel-2.30.9-mingw.tar.gz` from `libsdl-org/SDL`. `SDL2::SDL2-static` is
linked, so the final executable does not require `SDL2.dll`.

### 5. libcurl stub

`src/curlstub/` implements only the functions used by `relay_client.c` and
`network_discovery.c`: `curl_easy_init`, `_cleanup`, `_setopt`, `_perform`,
`_getinfo`, `_strerror`, `curl_slist_append`, `curl_slist_free_all`.
`curl_easy_perform` returns `CURLE_COULDNT_CONNECT`, so networking fails cleanly
instead of blocking startup.

### 6. Static recompilation sources

```bash
git clone --depth 1 https://github.com/GB-Recomp/pokered.git vendor/gbrecomp
```

The repository ships the generated `.c` files: no regeneration needed.

### 7. Windows fixes

```bash
python scripts/apply_windows_fixes.py \
    --runtime-dir vendor/gbrecomp/build/_deps/gb_recompiled-src/runtime \
    --cart-dir   vendor/gbrecomp \
    --repo-root  .
```

The script is idempotent and touches three files:

- `runtime/CMakeLists.txt` — replaces `serial_link.c` and
  `network_discovery.c` with `src/net_stubs.c` and `src/gles2_loader.c`; switches
  to `SDL2::SDL2-static`.
- `runtime/src/gb_asset_loader.c` — adds the `_WIN32` branch to
  `gb_chdir_to_exe_dir()`.
- `assets_manifest_pokered.h` — `Pg1AssetEntry` becomes an alias of
  `GBAssetEntry`.

### 8. CMake and Ninja

```bash
cmake -S vendor/gbrecomp -B vendor/gbrecomp/build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_FLAGS="-Isrc -include src/win_compat.h" \
  -DCMAKE_CXX_FLAGS="-Isrc -include src/win_compat.h" \
  -DCURL_LIBRARY=vendor/libcurl.a \
  -DCURL_INCLUDE_DIR=src/curlstub/include \
  -DSDL2_DIR=vendor/SDL2-2.30.9/x86_64-w64-mingw32/lib/cmake/SDL2

ninja -C vendor/gbrecomp/build
```

`CC` and `CXX` point at `tools/zigcc.cmd` and `tools/zigcxx.cmd`.

## Verification

```bash
./dist/pokered.exe
```

Expected log:

```
[LAUNCH] Starting Pokemon Red [pokered]
[SDL] Window created.
[SDL] Creating GL context...
[assets] pokered: ROM verified (sha1 OK), extracting 116 sections to assets/pokered/
[assets] pokered: extraction complete
```

The process stays alive and the window shows the game.

## Generated source layout

`pokered_funcs_*.c` holds the translated code, `pokered_dispatch_chunk_*.c` the
dispatch trampolines, `pokered_rom.c` the BSS buffer the ROM is read into at
startup. The ROM is **not** embedded in the executable: it is loaded from
`roms/pokered.gb` and verified with SHA-1 before use.
