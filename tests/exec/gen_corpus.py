#!/usr/bin/env python3
"""Materializes the Tether 0.1 execution corpora on disk.

Hand corpus (tests/exec/hand/): 500 programs drawn from the authored
families of families.py — 492 positive rows (51 families, 9 or 10 seeds
each, distributed deterministically) and the 8 negative compile-fail rows.

Fuzz corpus (tests/exec/fuzz/): 9000 programs — 7500 differential-valid
rows from fuzz.gen_valid (each carrying its exact expected output computed
by the same generation walk) and 1500 robustness rows from
fuzz.gen_mutation over separately-seeded valid programs.

Both corpora are deterministic: the same tree regenerates byte-identical
files. Expectations ride in each file's comment header, parsed by
run_exec_suite.py.
"""

from __future__ import annotations

import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from families import FAMILIES, NEGATIVES, PRELUDE  # noqa: E402
from fuzz import gen_mutation, gen_valid  # noqa: E402

HAND_TOTAL = 500
FUZZ_VALID = 7500
FUZZ_ROBUST = 1500


def write_test(path: str, name: str, source: str, expect: dict) -> None:
    lines = [f"// name: {name}"]
    if expect.get("mode") == "compile-fail":
        lines.append("// mode: compile-fail")
        lines.append(f"// expect-diag: {expect['diag']}")
    elif expect.get("mode") == "robust":
        lines.append("// mode: robust")
    else:
        lines.append("// mode: run")
        lines.append(f"// expect-exit: {expect['exit']}")
        lines.append(f"// expect-stdout-json: {json.dumps(expect['stdout'])}")
        lines.append(f"// expect-stderr-json: {json.dumps(expect['stderr'])}")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n" + source)


def main() -> int:
    here = os.path.dirname(os.path.abspath(__file__))
    hand_dir = os.path.join(here, "hand")
    fuzz_dir = os.path.join(here, "fuzz")
    for directory in (hand_dir, fuzz_dir):
        os.makedirs(directory, exist_ok=True)
        for name in os.listdir(directory):
            if name.endswith(".tth"):
                os.remove(os.path.join(directory, name))

    negatives = len(NEGATIVES)
    positive_total = HAND_TOTAL - negatives
    base = positive_total // len(FAMILIES)
    extra = positive_total - base * len(FAMILIES)

    written = 0
    for index, (name, _seeds, make) in enumerate(FAMILIES):
        count = base + (1 if index < extra else 0)
        for seed in range(count):
            source, expect = make(seed)
            path = os.path.join(hand_dir, f"hand_{name}_{seed:03d}.tth")
            write_test(path, f"hand_{name}_{seed:03d}", source, expect)
            written += 1
    for name, variants, diag in NEGATIVES:
        for index, source in enumerate(variants):
            path = os.path.join(hand_dir, f"hand_{name}_{index:03d}.tth")
            write_test(path, f"hand_{name}_{index:03d}", source,
                       {"mode": "compile-fail", "diag": diag})
            written += 1
    print(f"hand corpus: {written} programs ({positive_total} positive + {negatives} negative)")

    valid = 0
    for seed in range(FUZZ_VALID):
        source, expect = gen_valid(seed)
        path = os.path.join(fuzz_dir, f"fuzz_valid_{seed:05d}.tth")
        write_test(path, f"fuzz_valid_{seed:05d}", source, expect)
        valid += 1
    robust = 0
    for seed in range(FUZZ_ROBUST):
        donor, _ = gen_valid(1_000_000 + seed)
        mutated = gen_mutation(donor, seed)
        path = os.path.join(fuzz_dir, f"fuzz_robust_{seed:05d}.tth")
        write_test(path, f"fuzz_robust_{seed:05d}", mutated, {"mode": "robust"})
        robust += 1
    print(f"fuzz corpus: {valid + robust} programs ({valid} differential + {robust} robustness)")
    print(f"total: {written + valid + robust}")
    return 0 if written + valid + robust == HAND_TOTAL + FUZZ_VALID + FUZZ_ROBUST else 1


if __name__ == "__main__":
    sys.exit(main())
