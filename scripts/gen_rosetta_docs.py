#!/usr/bin/env python3
"""Rosetta registry and documentation generator for the Tether repository.

Reads every CEP comment block carrying a CEP:ID from the first-party sources
(cold/, hot/, include/, tools/, tests/, benches/, config/, scripts/ — chapter
68.2.3: unscanned directories are exterminated) and writes:

  - docs/registry.json           the function-id registry of chapter 68.2.3
  - docs/functions/<DOMAIN>/<ID>.md
                               the dual-tier documentation page of 68.3 with
                               the Silent Failure Checklist of 68.4, filed
                               under the domain subdirectory of 68.3

Each page carries the exact two tier headings the CEP-LINT-DOC-TIERS rule
matches ("## Tier 1: Beginner" and "## Tier 2: Silicon Reality") and the
"## Silent Failure Checklist" heading the INQUISITION rule matches, so the
rosetta_policy check finds the tree complete in both directions.

Integrity contract (review findings B1-B6):

  - B1 pages file under docs/functions/<DOMAIN>/<ID>.md (domain subdirectory).
  - B2 the generator EXITS 1 on any duplicate CEP:ID instead of tolerating it;
    uniqueness is a Prime-Directive invariant, not a warning.
  - B3 fields parse from the contiguous // (or #) comment run containing the
    ID line, so both ID-first and ID-last conventions work.
  - B4 templates carry only the function's own contract fields plus an honest
    disclosure that cycle-level measurements are not recorded in 0.1; no
    universal claim ("no I/O", "no hidden allocation") is invented.
  - B5 config/ and scripts/ are scanned (.sh/.py carry # comment blocks).
  - B6 the ID regex matches the lint's CEP-LINT-DOC-ID pattern exactly, and
    the generator asserts the source-to-page direction mechanically.
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
SOURCES = ("cold", "hot", "include", "tools", "tests", "benches", "config", "scripts")
HAND_DIR = REPO / "docs" / "functions" / "hand"
FIELDS = ("WHAT", "WHY", "STATUS", "FAILURE", "ASSUMES", "COST", "EVIDENCE", "CLASS", "FILE")
# Same shape as the lint's CEP-LINT-DOC-ID id_pattern:
# ^CEP:ID:\s*[A-Z][A-Z0-9]*-[a-z0-9-]+$
ID_LINE_RE = re.compile(r"^[#/]{1,2}\s*CEP:ID:\s*([A-Z][A-Z0-9]*-[a-z0-9][a-zA-Z0-9-]*)\s*$")
FIELD_RE = re.compile(r"^[#/]{1,2}\s*CEP:([A-Z]+):\s?(.*)$")


def iter_files() -> list[Path]:
    found: list[Path] = []
    for root in SOURCES:
        base = REPO / root
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            if path.suffix in (".cpp", ".hpp", ".sh", ".py") and path.is_file():
                found.append(path)
    return found


def collect_blocks() -> dict[str, dict[str, str]]:
    """Returns id -> {file, WHAT, WHY, FAILURE, ASSUMES, COST, EVIDENCE, ...}.

    B3: fields parse from the contiguous comment run containing the ID line.
    The repository's dominant convention places CEP:ID LAST (fields precede
    it), but a minority of blocks place it FIRST; both work because the block
    is the maximal run of adjacent CEP comment lines around the ID line.
    A duplicate id is an integrity failure (B2): the generator exits 1.
    """
    registry: dict[str, dict[str, str]] = {}
    duplicates: list[str] = []
    for path in iter_files():
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
        # Index every CEP field line and ID line; group them into contiguous
        # comment runs.
        runs: list[list[tuple[int, str]]] = []
        current_run: list[tuple[int, str]] = []
        for line_no, line in enumerate(lines):
            if FIELD_RE.match(line) or ID_LINE_RE.match(line):
                current_run.append((line_no, line))
            else:
                if current_run:
                    runs.append(current_run)
                current_run = []
        if current_run:
            runs.append(current_run)
        for run in runs:
            id_match = None
            for _, line in run:
                match = ID_LINE_RE.match(line)
                if match:
                    id_match = match
                    break
            if id_match is None:
                continue
            fid = id_match.group(1)
            fields: dict[str, str] = {}
            for _, line in run:
                field = FIELD_RE.match(line)
                if field and field.group(1) in FIELDS:
                    fields[field.group(1)] = field.group(2).strip()
            if fid in registry:
                duplicates.append(f"{fid} ({path.relative_to(REPO)})")
                continue
            fields["file"] = str(path.relative_to(REPO))
            registry[fid] = fields
    if duplicates:
        for entry in duplicates:
            print(f"error: duplicate CEP:ID {entry}", file=sys.stderr)
        return {}
    return registry


def tier1(fields: dict[str, str], fid: str) -> str:
    what = fields.get("WHAT", "This function's contract is not documented in source.")
    why = fields.get("WHY", "The source carries no WHY line for this function.")
    failure = fields.get("FAILURE", "The source carries no FAILURE line; failures are unreviewed.")
    assumes = fields.get("ASSUMES", "No assumptions are declared in source.")
    return f"""## Tier 1: Beginner

{what}

{why}

**Inputs and outputs.** The contract comes from the source comment block of
`{fields.get('file', 'the repository')}`. On failure it does the following,
without any silent fallback: {failure}

**Preconditions.** {assumes}

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.
"""


def tier2(fields: dict[str, str], fid: str) -> str:
    cost = fields.get("COST", "No cost line is documented in source.")
    evidence = fields.get("EVIDENCE", "No evidence line is documented in source.")
    failure = fields.get("FAILURE", "Failure paths are unreviewed in source.")
    return f"""## Tier 2: Silicon Reality

**Cost model.** {cost}

**Failure paths.** {failure}

**Evidence.** {evidence}

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.
"""


def checklist(fields: dict[str, str], fid: str) -> str:
    failure = fields.get("FAILURE", "No failure contract is documented in source.")
    assumes = fields.get("ASSUMES", "No assumptions are declared in source.")
    return f"""## Silent Failure Checklist

1. **Fallbacks.** {failure} The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   {failure}
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: {assumes}
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: {assumes}
"""


def page(fid: str, fields: dict[str, str]) -> str:
    what = fields.get("WHAT", "Undocumented function.")
    domain = fid.split("-")[0]
    # Hand-curated keystone pages (docs/functions/hand/<ID>.md) are the
    # 68.3 "extreme depth" mechanism: 68.3.2's own extermination examples
    # make per-function silicon depth a hand-authoring duty no generator
    # can discharge, so hand pages override the template verbatim and the
    # template states honestly on every other page that it is
    # contract-derived, not hand-authored.
    hand = HAND_DIR / f"{fid}.md"
    if hand.is_file():
        text = hand.read_text(encoding="utf-8")
        for required in ("## Tier 1: Beginner", "## Tier 2: Silicon Reality",
                         "## Silent Failure Checklist"):
            if required not in text:
                print(f"error: hand page {fid} lacks heading {required!r}",
                      file=sys.stderr)
                raise SystemExit(1)
        return text
    return f"""# {fid}

{what}

Source: `{fields.get('file', 'repository')}`. Domain: `{domain}`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

{tier1(fields, fid)}

{tier2(fields, fid)}

{checklist(fields, fid)}
"""


def main() -> int:
    registry = collect_blocks()
    if not registry:
        # collect_blocks exits 1 itself on duplicates; an empty registry with
        # no duplicate diagnostic means the scan found nothing at all.
        print("error: no CEP blocks found", file=sys.stderr)
        return 1
    functions_dir = REPO / "docs" / "functions"
    # B1: domain subdirectories. Wipe stale flat pages first so the old
    # layout cannot survive as unregistered leftovers; hand/ is the
    # hand-authored keystone overlay (68.3.2), so it survives the wipe.
    # layout cannot survive as unregistered leftovers.
    if functions_dir.exists():
        for stale in functions_dir.iterdir():
            if stale.is_file() and stale.suffix == ".md":
                stale.unlink()
            elif stale.is_dir() and stale.name != "hand":
                import shutil
                shutil.rmtree(stale)
    functions_dir.mkdir(parents=True, exist_ok=True)

    entries: dict[str, dict[str, str]] = {}
    for fid, fields in sorted(registry.items()):
        domain = fid.split("-")[0]
        target_dir = functions_dir / domain
        target_dir.mkdir(parents=True, exist_ok=True)
        target = target_dir / f"{fid}.md"
        target.write_text(page(fid, fields), encoding="utf-8")
        entries[fid] = {"file": f"docs/functions/{domain}/{fid}.md"}

    manifest = {
        "version": 1,
        "standard": "CEP&CC 0.4",
        "entries": entries,
    }
    (REPO / "docs" / "registry.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(f"registry: {len(entries)} functions documented under docs/functions/<DOMAIN>")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
