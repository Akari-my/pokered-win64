# pokered — native Windows 11 port

Turns the **Pokémon Red** disassembly (`pret/pokered`) into a native Windows x64 executable, `pokered.exe`, with no emulator.

The game is not interpreted at runtime: the Game Boy code is translated into C and compiled into x64 machine code. The result is a regular `.exe` that can be launched with a double-click.

## Running the game

Double-click `dist\pokered.exe`. On first launch, `dist\assets\` is created with the data extracted from the ROM; subsequent launches start immediately.

In-game: **Esc** opens the menu (palette, audio, save states, restart game). Save files are written to `pokered.sav` next to the executable.

## Building the project

```bash
pip install ziglang cmake
./build.sh
```

The script runs the entire build pipeline: downloads RGBDS 1.0.4, compiles the repository tools, assembles the ROM, downloads SDL2, applies the Windows fixes to the runtime, and produces `dist/pokered.exe`.

See [`docs/BUILD.md`](docs/BUILD.md) for details.

## Repository contents

| Path | Contents |
|---|---|
| `build.sh` | Complete build pipeline, from scratch to `dist/pokered.exe` |
| `scripts/apply_windows_fixes.py` | Applies Win32 fixes to the runtime, idempotently |
| `scripts/gen_loader.py` | Generates the runtime GLES2 loader |
| `src/net_stubs.c` | Stubs for POSIX-only link-cable modules |
| `src/win_compat.h` | `mkdir` and `GL_APICALL` compatibility |
| `src/curlstub/` | Minimal libcurl stub (8 functions used) |
| `src/gles2_loader.c` | 35 GLES2 entry points resolved via `SDL_GL_GetProcAddress` |
| `src/GLES2/` | Khronos GLES2 headers |
| `tools/zigcc.cmd`, `tools/zigcxx.cmd` | Zig wrappers for CMake |

## The six required fixes

The `gb-recompiled` runtime is designed for Linux/macOS. Building it on Windows required six changes, all implemented in `scripts/apply_windows_fixes.py` or under `src/`:

1. **Missing libcurl** — A minimal stub providing only the 8 functions used by the rendezvous client. Single-player gameplay is unaffected.
2. **Missing GLES2 headers** — Retrieved from Khronos and included in `src/GLES2/`.
3. **Missing `sys/socket.h` and `arpa/inet.h`** — `serial_link.c` and `network_discovery.c` are POSIX-only; they are replaced by `src/net_stubs.c`.
4. **`mkdir(path, mode)`** — On Windows, this becomes `_mkdir(path)`, which takes a single argument. Fixed using `-include src/win_compat.h`.
5. **GLES2 not exported by `opengl32`** — `opengl32` only supports up to GL 1.1; the 35 GLES2 entry points are resolved at runtime via `SDL_GL_GetProcAddress`.
6. **`gb_chdir_to_exe_dir()` missing a Windows branch** — The function caused startup to abort; it was implemented using `GetModuleFileNameA` + `_chdir`.

## Known limitations

- **Link cable and LAN discovery are disabled**: the two POSIX modules are replaced by stubs. Single-player gameplay is unaffected.
- **Runtime layer**: The executable includes the layer that reproduces the Game Boy's PPU and APU, because the game code directly controls this hardware. No static-recompilation build can do without it.
- **Not visually verified**: The build was validated for startup, ROM SHA-1 verification, and asset extraction, but not for on-screen rendering.

## License and copyrighted content

The code in this repository (scripts, stubs, patches, and documentation) is released under the MIT license — see [`LICENSE`](LICENSE).

**Neither the ROM (`pokered.gb`) nor the compiled executable is included or should be published**: both contain material owned by Nintendo. They are excluded by `.gitignore`. Anyone cloning this repository must obtain a ROM legally and build it locally.

The `pret/pokered` disassembly has its own license, which should be consulted separately.
