#!/usr/bin/env python3
"""Applica le correzioni di portabilita' Windows al runtime gb-recompiled.

Il runtime viene scaricato da CMake in build/_deps/gb_recompiled-src/ e non e'
un repository git, quindi non possiamo distribuire un .patch tradizionale.
Questo script applica le stesse modifiche in modo idempotente: puo' essere
eseguito piu' volte senza danneggiare i sorgenti.

Uso:
    python apply_windows_fixes.py --runtime-dir <percorso>/runtime --repo-root <percorso>/ciao
"""

import argparse
import re
import sys
from pathlib import Path

MARKER = "GBRT_WINDOWS_PATCH_APPLIED"


def read(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="surrogateescape")


def write(path: Path, text: str) -> None:
    path.write_text(text, encoding="utf-8", errors="surrogateescape")


def patch_cmake(runtime: Path, repo_root: Path) -> bool:
    """Sostituisce i moduli POSIX-only con gli stub e collega SDL2 staticamente."""
    path = runtime / "CMakeLists.txt"
    src = read(path)
    original = src

    stubs = (repo_root / "src" / "net_stubs.c").as_posix()
    loader = (repo_root / "src" / "gles2_loader.c").as_posix()

    src = src.replace(
        "    src/serial_link.c\n    src/network_discovery.c\n",
        f"    {stubs}\n    {loader}\n",
    )
    # Se i file erano gia' stati sostituiti ma con percorsi diversi, riscrivi.
    src = re.sub(
        r"^    .*net_stubs\.c\n    .*gles2_loader\.c\n",
        f"    {stubs}\n    {loader}\n",
        src,
        flags=re.M,
    )

    src = src.replace(
        "target_link_libraries(gbrt PUBLIC SDL2::SDL2)",
        "target_link_libraries(gbrt PUBLIC SDL2::SDL2-static)",
    )

    if src != original:
        write(path, src)
        return True
    return False


def patch_asset_loader(runtime: Path) -> bool:
    """Aggiunge a gb_chdir_to_exe_dir() il ramo Windows mancante."""
    path = runtime / "src" / "gb_asset_loader.c"
    src = read(path)
    original = src

    if "#include <windows.h>" not in src:
        src = src.replace(
            "#if defined(__APPLE__)\n#include <mach-o/dyld.h>\n#endif\n",
            "#if defined(__APPLE__)\n#include <mach-o/dyld.h>\n#endif\n"
            "\n#if defined(_WIN32)\n#include <windows.h>\n#include <direct.h>\n#endif\n",
            1,
        )

    # Sostituisce il ramo "unsupported platform" con l'implementazione Win32.
    pattern = re.compile(
        r"#else\n    /\* Windows / unknown.*?#endif\n#if defined\(__linux__\) \|\| defined\(__APPLE__\)",
        re.S,
    )
    replacement = (
        "#elif defined(_WIN32)\n"
        "    DWORD n = GetModuleFileNameA(NULL, buf, (DWORD)sizeof(buf));\n"
        "    if (n == 0 || n >= sizeof(buf)) {\n"
        '        LOG("GetModuleFileNameA failed");\n'
        "        return false;\n"
        "    }\n"
        "#else\n"
        "    /* Unknown platform: bail out. */\n"
        "    (void)buf;\n"
        '    LOG("gb_chdir_to_exe_dir: unsupported platform");\n'
        "    return false;\n"
        "#endif\n"
        "#if defined(_WIN32)\n"
        "    char* sep = strrchr(buf, '\\\\');\n"
        "    if (!sep) sep = strrchr(buf, '/');\n"
        "    if (!sep) return false;\n"
        "    *sep = '\\0';\n"
        "    if (_chdir(buf) != 0) {\n"
        '        LOG("_chdir(%s) failed", buf);\n'
        "        return false;\n"
        "    }\n"
        "    return true;\n"
        "#elif defined(__linux__) || defined(__APPLE__)"
    )
    # lambda: re.sub interpreta \0 e \\ nel replacement, la lambda li preserva
    src, count = pattern.subn(lambda m: replacement, src, count=1)

    if src != original:
        write(path, src)
        return True
    return False


def patch_manifest(cart: Path) -> bool:
    """Fa coincidere Pg1AssetEntry con GBAssetEntry invece di duplicarne il layout."""
    path = cart / "assets_manifest_pokered.h"
    if not path.exists():
        return False
    src = read(path)
    original = src

    src = src.replace(
        "#ifndef PG1_ASSET_ENTRY_DEFINED\n"
        "#define PG1_ASSET_ENTRY_DEFINED\n"
        "typedef struct {\n"
        "    uint32_t rom_offset;\n"
        "    uint32_t size;\n"
        "    const char* path;\n"
        "} Pg1AssetEntry;\n"
        "#endif\n",
        '#include "gb_asset_loader.h"\n'
        "\n"
        "#ifndef PG1_ASSET_ENTRY_DEFINED\n"
        "#define PG1_ASSET_ENTRY_DEFINED\n"
        "typedef GBAssetEntry Pg1AssetEntry;\n"
        "#endif\n",
        1,
    )

    if src != original:
        write(path, src)
        return True
    return False


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--runtime-dir", required=True, type=Path)
    parser.add_argument("--cart-dir", required=True, type=Path)
    parser.add_argument("--repo-root", required=True, type=Path)
    args = parser.parse_args()

    runtime = args.runtime_dir.resolve()
    cart = args.cart_dir.resolve()
    repo_root = args.repo_root.resolve()

    if not (runtime / "CMakeLists.txt").exists():
        print(f"ERRORE: runtime non trovato in {runtime}", file=sys.stderr)
        return 1

    changed = []
    if patch_cmake(runtime, repo_root):
        changed.append("runtime/CMakeLists.txt")
    if patch_asset_loader(runtime):
        changed.append("runtime/src/gb_asset_loader.c")
    if patch_manifest(cart):
        changed.append("assets_manifest_pokered.h")

    if changed:
        print("Correzioni applicate:")
        for name in changed:
            print(f"  - {name}")
    else:
        print("Nessuna modifica necessaria: correzioni gia' presenti.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
