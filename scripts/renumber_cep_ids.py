#!/usr/bin/env python3
"""Renumber duplicate CEP:IDs across the first-party sources.

Sweep contract (review finding B2): the first occurrence of every duplicate
keeps its id; each later occurrence gets a fresh free id in the same series
(prefix-number range). Ids are only rewritten on their own `// CEP:ID: <id>`
(or `# CEP:ID: <id>` in scripts) line, so comment blocks stay intact. The
sweep is idempotent: a second run finds no duplicates and changes nothing.

Prints the renumbering map so the commit message can carry it.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
DIRS = ("cold", "hot", "include", "tools", "tests", "benches", "config", "scripts")
# Same shape as the lint's CEP-LINT-DOC-ID pattern: uppercase domain, dash,
# lowercase-alphanumeric-starting id; both // and # comment spellings occur.
ID_LINE = re.compile(r"^([#/]{1,2})\s*CEP:ID:\s*([A-Z][A-Z0-9]*-[a-z0-9][a-zA-Z0-9-]*)\s*$")


def iter_files() -> list[Path]:
    found: list[Path] = []
    for root in DIRS:
        base = REPO / root
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            if path.suffix in (".cpp", ".hpp", ".sh", ".py") and path.is_file():
                found.append(path)
    return found


def next_free(prefix: str, taken: set[str]) -> int:
    number = 1
    while f"{prefix}-{number}" in taken:
        number += 1
    return number


def main() -> int:
    # First pass: every id on its own line, in deterministic file order.
    occurrences: list[tuple[Path, int, str]] = []
    for path in iter_files():
        for line_no, line in enumerate(
                path.read_text(encoding="utf-8", errors="replace").splitlines()):
            match = ID_LINE.match(line)
            if match:
                occurrences.append((path, line_no, match.group(2)))
    taken = {fid for _, _, fid in occurrences}
    seen: set[str] = set()
    plan: dict[Path, dict[int, str]] = {}
    for path, line_no, fid in occurrences:
        if fid not in seen:
            seen.add(fid)
            continue
        prefix = fid.split("-")[0]
        fresh = f"{prefix}-{next_free(prefix, taken)}"
        taken.add(fresh)
        plan.setdefault(path, {})[line_no] = fresh
        print(f"{fid} -> {fresh} ({path.relative_to(REPO)}:{line_no + 1})")
    if not plan:
        print("no duplicates")
        return 0
    for path, rewrites in plan.items():
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
        for line_no, fresh in rewrites.items():
            marker = "#" if path.suffix in (".sh", ".py") else "//"
            lines[line_no] = f"{marker} CEP:ID: {fresh}"
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
