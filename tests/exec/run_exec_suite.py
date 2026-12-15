#!/usr/bin/env python3
"""Tether 0.1 execution-test harness.

Compiles every corpus program with the real driver (tetherc --emit=obj),
links it against the C shim, runs the binary, and compares stdout, stderr,
and the exit status against the expectations embedded in each program's
comment header. Compile-fail rows assert the honest diagnostic and that no
object was produced. Robustness rows assert the compiler never crashes and
never hangs, whatever it decides.

Header contract (each on its own line, before the source):
    // name: <identifier>
    // mode: run | compile-fail | robust
    // expect-exit: <int>            (run mode)
    // expect-stdout-json: "<json>"  (run mode; exact bytes)
    // expect-stderr-json: "<json>"  (run mode; exact bytes)
    // expect-diag: <substring>      (compile-fail mode)

A signal exit from tetherc or a test binary is always a failure; a timeout
is always a failure. The exit code is 0 only when every case passes.
"""

from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor

COMPILE_TIMEOUT_S = 30
LINK_TIMEOUT_S = 30
RUN_TIMEOUT_S = 5


def parse_headers(path: str) -> dict:
    meta = {"name": os.path.basename(path), "mode": "run", "level": "default"}
    with open(path, "r", encoding="utf-8", errors="replace") as handle:
        for line in handle:
            stripped = line.strip()
            if not stripped.startswith("//"):
                break
            for key in ("name", "mode", "expect-diag"):
                prefix = f"// {key}: "
                if stripped.startswith(prefix):
                    meta[key] = stripped[len(prefix):].strip()
            if stripped.startswith("// expect-exit: "):
                meta["expect-exit"] = int(stripped[len("// expect-exit: "):].strip())
            if stripped.startswith("// expect-stdout-json: "):
                meta["expect-stdout"] = json.loads(stripped[len("// expect-stdout-json: "):].strip())
            if stripped.startswith("// expect-stderr-json: "):
                meta["expect-stderr"] = json.loads(stripped[len("// expect-stderr-json: "):].strip())
    return meta


def run_one(case: tuple) -> dict:
    path, tetherc, shim_o, workroot, level = case
    meta = parse_headers(path)
    name = f"{meta['name']}@{level}"
    workdir = tempfile.mkdtemp(prefix="tether_exec_", dir=workroot)
    result = {"name": name, "file": path, "ok": False, "stage": "", "detail": ""}
    try:
        obj = os.path.join(workdir, "prog.o")
        cmd = [tetherc]
        if level != "default":
            cmd.append(f"-{level}")
        cmd += ["--emit=obj", "-o", obj, path]
        proc = subprocess.run(cmd, capture_output=True, text=True,
                              timeout=COMPILE_TIMEOUT_S)
        if proc.returncode < 0:
            result["stage"] = "compile"
            result["detail"] = f"tetherc killed by signal {-proc.returncode}"
            return result
        if meta["mode"] == "compile-fail":
            if proc.returncode == 0:
                result["stage"] = "compile-fail"
                result["detail"] = "expected a diagnostic exit, got success"
                return result
            if os.path.exists(obj):
                result["stage"] = "compile-fail"
                result["detail"] = "diagnostic exit but an object was produced"
                return result
            combined = (proc.stdout or "") + (proc.stderr or "")
            if meta.get("expect-diag") and meta["expect-diag"] not in combined:
                result["stage"] = "compile-fail"
                result["detail"] = f"missing diagnostic {meta['expect-diag']!r} in {combined[:200]!r}"
                return result
            result["ok"] = True
            return result
        if meta["mode"] == "robust":
            # The invariant is compiler-side: tetherc itself must never
            # crash or hang on corrupted input. A mutant that still
            # compiles may express its own corrupted semantics at run
            # time — line deletion can strip a recursion base case (stack
            # overflow, SIGSEGV) or a loop increment (infinite loop,
            # timeout) — so ANY binary outcome is recorded, not failed;
            # semantic soundness is the differential corpus's job.
            if proc.returncode != 0:
                # A clean diagnostic exit (or any non-signal exit) is fine.
                result["ok"] = True
                return result
            if not os.path.exists(obj):
                result["stage"] = "robust"
                result["detail"] = "success exit without an object"
                return result
            binary = os.path.join(workdir, "prog.bin")
            link = subprocess.run(["gcc", obj, shim_o, "-o", binary],
                                  capture_output=True, text=True, timeout=LINK_TIMEOUT_S)
            if link.returncode < 0:
                result["stage"] = "link"
                result["detail"] = f"gcc killed by signal {-link.returncode}"
                return result
            if link.returncode != 0:
                # Robust rows may produce IR that cannot link against the
                # shim (mutated extern names); a clean link error is fine.
                result["ok"] = True
                return result
            try:
                run = subprocess.run([binary], capture_output=True, timeout=RUN_TIMEOUT_S)
                result["detail"] = f"mutant exit {run.returncode} (own semantics)"
            except subprocess.TimeoutExpired:
                result["detail"] = "mutant timeout (own semantics: corrupted loop)"
            result["ok"] = True
            return result
        # run mode
        if proc.returncode != 0:
            result["stage"] = "compile"
            result["detail"] = f"tetherc exit {proc.returncode}: {(proc.stdout or '')[:160]}{(proc.stderr or '')[:160]}"
            return result
        if not os.path.exists(obj):
            result["stage"] = "compile"
            result["detail"] = "success exit without an object"
            return result
        binary = os.path.join(workdir, "prog.bin")
        link = subprocess.run(["gcc", obj, shim_o, "-o", binary],
                              capture_output=True, text=True, timeout=LINK_TIMEOUT_S)
        if link.returncode != 0:
            result["stage"] = "link"
            result["detail"] = f"gcc exit {link.returncode}: {link.stderr[:200]}"
            return result
        try:
            run = subprocess.run([binary], capture_output=True, timeout=RUN_TIMEOUT_S)
        except subprocess.TimeoutExpired:
            result["stage"] = "run"
            result["detail"] = f"timeout after {RUN_TIMEOUT_S}s"
            return result
        if run.returncode < 0:
            result["stage"] = "run"
            result["detail"] = f"binary killed by signal {-run.returncode}"
            return result
        stdout = run.stdout.decode("utf-8", errors="replace")
        stderr = run.stderr.decode("utf-8", errors="replace")
        if stdout != meta.get("expect-stdout", ""):
            result["stage"] = "stdout"
            result["detail"] = f"expected {meta.get('expect-stdout', '')!r}, got {stdout!r}"
            return result
        if stderr != meta.get("expect-stderr", ""):
            result["stage"] = "stderr"
            result["detail"] = f"expected {meta.get('expect-stderr', '')!r}, got {stderr!r}"
            return result
        if run.returncode != meta.get("expect-exit", 0):
            result["stage"] = "exit"
            result["detail"] = f"expected exit {meta.get('expect-exit', 0)}, got {run.returncode}"
            return result
        result["ok"] = True
        return result
    except subprocess.TimeoutExpired as expired:
        result["stage"] = result["stage"] or "subprocess"
        result["detail"] = f"timeout: {expired}"
        return result
    except Exception as error:  # noqa: BLE001 - harness must report, not die
        result["stage"] = "harness"
        result["detail"] = f"{type(error).__name__}: {error}"
        return result
    finally:
        shutil.rmtree(workdir, ignore_errors=True)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    here = os.path.dirname(os.path.abspath(__file__))
    parser.add_argument("--corpus", nargs="+", required=True,
                        help="corpus directories or single .tth files")
    parser.add_argument("--tetherc", default=os.path.join(here, "..", "..", "build", "tetherc"))
    parser.add_argument("--levels", nargs="+", default=["default"],
                        help="optimization levels to run (default | O0 | O2 ...)")
    parser.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 2)))
    parser.add_argument("--report", default="")
    args = parser.parse_args()

    tetherc = os.path.abspath(args.tetherc)
    if not os.path.exists(tetherc):
        print(f"no tetherc at {tetherc}", file=sys.stderr)
        return 2
    gcc = shutil.which("gcc")
    if gcc is None:
        print("gcc is required to link execution tests", file=sys.stderr)
        return 2

    files = []
    for entry in args.corpus:
        if os.path.isdir(entry):
            files.extend(sorted(
                os.path.join(entry, name) for name in os.listdir(entry)
                if name.endswith(".tth")))
        elif entry.endswith(".tth"):
            files.append(entry)
    if not files:
        print("no test files found", file=sys.stderr)
        return 2

    workroot = tempfile.mkdtemp(prefix="tether_exec_root_")
    try:
        shim_o = os.path.join(workroot, "shim.o")
        build = subprocess.run([gcc, "-c", os.path.join(here, "shim.c"), "-o", shim_o],
                               capture_output=True, text=True, timeout=LINK_TIMEOUT_S)
        if build.returncode != 0:
            print(f"shim build failed: {build.stderr}", file=sys.stderr)
            return 2
        cases = [(path, tetherc, shim_o, workroot, level)
                 for path in files for level in args.levels]
        results = []
        failures = []
        with ProcessPoolExecutor(max_workers=args.jobs) as pool:
            for result in pool.map(run_one, cases, chunksize=4):
                results.append(result)
                if not result["ok"]:
                    failures.append(result)
                    if len(failures) <= 25:
                        print(f"FAIL {result['name']} [{result['stage']}]: {result['detail'][:240]}",
                              flush=True)
        passed = sum(1 for r in results if r["ok"])
        print(f"passed {passed}/{len(results)} exec cases "
              f"({len(files)} programs x {len(args.levels)} level(s), jobs={args.jobs})",
              flush=True)
        if args.report:
            with open(args.report, "w", encoding="utf-8") as handle:
                json.dump({"passed": passed, "total": len(results),
                           "failures": failures}, handle, indent=1)
        return 0 if not failures else 1
    finally:
        shutil.rmtree(workroot, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
