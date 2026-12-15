#!/usr/bin/env python3
"""Second fuzzer wave: 8000 fresh-seed programs on the 0.2.1 surface.

Valid rows (6600) draw from the extended statement generator —
references (&x / &mut x through derefs), multi-payload enum matches,
value-base indexing, and variant-let — with seeds disjoint from the
first wave (2_000_000+) so no program repeats. Robustness rows (1400)
mutate separately-seeded donors (3_000_000+).

Run:
    python3 tests/exec/gen_fuzz2.py
    python3 tests/exec/run_exec_suite.py --corpus tests/exec/fuzz2 --jobs 8
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fuzz import gen_mutation, gen_valid  # noqa: E402

WAVE2_VALID = 6600
WAVE2_ROBUST = 1400


def write_test(path: str, name: str, source: str, expect: dict) -> None:
    lines = [f"// name: {name}"]
    if expect.get("mode") == "robust":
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
    fuzz2_dir = os.path.join(here, "fuzz2")
    os.makedirs(fuzz2_dir, exist_ok=True)
    for name in os.listdir(fuzz2_dir):
        if name.endswith(".tth"):
            os.remove(os.path.join(fuzz2_dir, name))
    for index in range(WAVE2_VALID):
        seed = 2_000_000 + index
        source, expect = gen_valid(seed)
        name = f"fuzz2_valid_{index:05d}"
        write_test(os.path.join(fuzz2_dir, f"{name}.tth"), name, source, expect)
    for index in range(WAVE2_ROBUST):
        donor, _ = gen_valid(3_000_000 + index)
        name = f"fuzz2_robust_{index:05d}"
        write_test(os.path.join(fuzz2_dir, f"{name}.tth"), name,
                   gen_mutation(donor, 4_000_000 + index),
                   {"mode": "robust"})
    print(f"total: {WAVE2_VALID + WAVE2_ROBUST}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
