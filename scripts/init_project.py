#!/usr/bin/env python3
"""Turn a fresh copy of the Golden Path template into your own component.

    python3 scripts/init_project.py --name motor_ctrl [--dry-run]

Renames the sample component (files, CMake target, header guard, C prefix, factory.yaml
project name) from "ringbuf" to <name>. Standard library only; runs on Windows, Linux, macOS.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OLD = "ringbuf"
SKIP_DIRS = {".git", "build", ".factory", ".factory-out"}
TEXT_SUFFIXES = {".c", ".h", ".cpp", ".hpp", ".txt", ".cmake", ".json", ".yaml", ".yml", ".md", ".py"}
NAME_RE = re.compile(r"^[a-z][a-z0-9_]{1,30}$")


def candidates() -> list[Path]:
    files = []
    for path in ROOT.rglob("*"):
        if any(part in SKIP_DIRS for part in path.relative_to(ROOT).parts):
            continue
        if path.is_file() and (path.suffix in TEXT_SUFFIXES or path.name == "CMakeLists.txt"):
            if path.resolve() != Path(__file__).resolve():
                files.append(path)
    return files


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--name", required=True, help="new component name: lower_snake_case, e.g. motor_ctrl")
    parser.add_argument("--dry-run", action="store_true", help="show what would change without writing")
    args = parser.parse_args()

    new = args.name
    if not NAME_RE.match(new):
        print(f"error: '{new}' must be lower_snake_case (letters, digits, underscore; start with a letter)")
        return 2
    if new == OLD:
        print("nothing to do")
        return 0

    replacements = [(OLD.upper(), new.upper()), (OLD, new)]
    changed = 0
    for path in candidates():
        text = path.read_text(encoding="utf-8")
        updated = text
        for a, b in replacements:
            updated = updated.replace(a, b)
        if updated != text:
            changed += 1
            print(f"edit   {path.relative_to(ROOT)}")
            if not args.dry_run:
                path.write_text(updated, encoding="utf-8")

    # Rename files and directories deepest-first so parents move after children.
    for path in sorted(ROOT.rglob(f"*{OLD}*"), key=lambda p: len(p.parts), reverse=True):
        if any(part in SKIP_DIRS for part in path.relative_to(ROOT).parts):
            continue
        target = path.with_name(path.name.replace(OLD, new))
        print(f"rename {path.relative_to(ROOT)} -> {target.relative_to(ROOT)}")
        if not args.dry_run:
            path.rename(target)

    print(f"\n{'Would update' if args.dry_run else 'Updated'} {changed} files.")
    if not args.dry_run:
        print("Next: cmake --workflow --preset dev   (or reopen in the DevContainer)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
