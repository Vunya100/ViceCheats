#!/usr/bin/env python3
"""ViceCheats build script.

The source is kept as small text parts (src/core, src/ui, src/main.txt) that are
concatenated into build/part1_core.hpp, build/part2_ui.hpp and build/main.cpp,
then compiled into dist/ViceCheats.asi with Zig's C++ compiler.

Usage:
    python build.py             generate + compile dist/ViceCheats.asi
    python build.py --src       only generate the C++ files in build/
    python build.py --release   compile and pack dist/ViceCheats-<version>.zip

Requirements: Python 3.9+ and Zig 0.17.x (tested with 0.17.1).
If zig is not in PATH, point the ZIG environment variable at zig.exe:
    set ZIG=C:\\path\\to\\zig.exe
"""

from __future__ import annotations

import os
import pathlib
import re
import shutil
import subprocess
import sys
import zipfile

ROOT = pathlib.Path(__file__).resolve().parent
SRC = ROOT / "src"
INC = ROOT / "include"
BUILD = ROOT / "build"
DIST = ROOT / "dist"

CORE_PARTS = ["core1.txt", "core2.txt", "core3.txt", "core4.txt", "core5.txt"]
UI_PARTS = ["ui1.txt", "ui2.txt", "ui3.txt", "ui4.txt", "ui5.txt", "ui6.txt"]


def read_version() -> str:
    text = (SRC / "core" / "core1.txt").read_text(encoding="utf-8")
    m = re.search(r'kMenuVersion\s*=\s*"([^"]+)"', text)
    return m.group(1) if m else "0.0"


def concat(folder: str, names: list[str], out_name: str) -> None:
    data = b""
    for name in names:
        b = (SRC / folder / name).read_bytes().replace(b"\r\n", b"\n")
        if b and not b.endswith(b"\n"):
            b += b"\n"
        data += b
    (BUILD / out_name).write_bytes(data)
    print(f"  {out_name:<16} {len(data):>8} bytes")


def generate_sources() -> None:
    BUILD.mkdir(exist_ok=True)
    print("Generating C++ sources:")
    concat("core", CORE_PARTS, "part1_core.hpp")
    concat("ui", UI_PARTS, "part2_ui.hpp")
    main = (SRC / "main.txt").read_bytes().replace(b"\r\n", b"\n")
    (BUILD / "main.cpp").write_bytes(main)
    print(f"  {'main.cpp':<16} {len(main):>8} bytes")


def find_zig() -> str | None:
    env = os.environ.get("ZIG")
    if env:
        return env
    found = shutil.which("zig")
    if found:
        return found
    for cand in (
        ROOT / "zig" / "zig.exe",
        pathlib.Path.home() / "zig" / "zig.exe",
    ):
        if cand.is_file():
            return str(cand)
    return None


def compile_asi(zig: str, version: str) -> pathlib.Path:
    DIST.mkdir(exist_ok=True)
    out = DIST / "ViceCheats.asi"
    cmd = [
        zig, "c++",
        "-target", "x86_64-windows-gnu",
        "-shared", "-O2", "-std=c++17",
        "-Wall", "-Wextra", "-Wno-unused-parameter",
        "-I", str(INC),
        "-o", str(out),
        str(BUILD / "main.cpp"),
    ]
    print("Compiling:", " ".join(cmd))
    r = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
    if r.stdout.strip():
        print(r.stdout.rstrip())
    if r.stderr.strip():
        print(r.stderr.rstrip())
    if r.returncode != 0:
        raise SystemExit(r.returncode)
    print(f"Built {out} ({out.stat().st_size} bytes, v{version})")
    return out


def make_release(asi: pathlib.Path, version: str) -> pathlib.Path:
    zpath = DIST / f"ViceCheats-v{version}.zip"
    extra = ["README.md", "LICENSE", "NOTICE.md"]
    with zipfile.ZipFile(zpath, "w", zipfile.ZIP_DEFLATED) as z:
        z.write(asi, "ViceCheats.asi")
        for name in extra:
            p = ROOT / name
            if p.is_file():
                z.write(p, name)
    print(f"Packed {zpath} ({zpath.stat().st_size} bytes)")
    return zpath


def main() -> None:
    version = read_version()
    generate_sources()
    if "--src" in sys.argv:
        return
    zig = find_zig()
    if not zig:
        print("error: zig was not found. Install Zig 0.17.x and add it to PATH, or set the ZIG environment variable.")
        raise SystemExit(1)
    asi = compile_asi(zig, version)
    if "--release" in sys.argv:
        make_release(asi, version)


if __name__ == "__main__":
    main()
