#!/usr/bin/env python3
"""Check that every NAMESPACE::NATIVE( call in the generated sources exists in include/natives.h.

Run after `python build.py --src` (or a full build):
    python tools/check_natives.py
"""

from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
NATIVES = ROOT / "include" / "natives.h"
GENERATED = [ROOT / "build" / "part1_core.hpp", ROOT / "build" / "part2_ui.hpp"]


def load_natives() -> dict[str, set[str]]:
    text = NATIVES.read_text(encoding="utf-8", errors="replace")
    namespace = None
    funcs: dict[str, set[str]] = {}
    for line in text.splitlines():
        m = re.match(r"namespace (\w+)", line)
        if m:
            namespace = m.group(1)
            continue
        m = re.search(r"static inline [^(]*?\b(\w+)\s*\(", line)
        if m and namespace:
            funcs.setdefault(namespace, set()).add(m.group(1))
    return funcs


def main() -> int:
    funcs = load_natives()
    used: set[tuple[str, str]] = set()
    missing_files = []
    for path in GENERATED:
        if not path.is_file():
            missing_files.append(path)
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        used.update(re.findall(r"\b([A-Z][A-Z0-9_]+)::(\w+)\s*\(", text))
    if missing_files:
        for p in missing_files:
            print(f"missing generated file: {p.relative_to(ROOT)} (run build.py first)")
        return 2

    missing = sorted(f"{ns}::{fn}" for ns, fn in used if fn not in funcs.get(ns, set()))
    print(f"used natives: {len(used)}, missing: {len(missing)}")
    for item in missing:
        ns, fn = item.split("::", 1)
        candidates = sorted(k for k, v in funcs.items() if fn in v)
        print(f"  MISSING {item}" + (f" (found in: {', '.join(candidates)})" if candidates else ""))
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
