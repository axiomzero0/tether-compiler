"""Hand-authored Tether 0.1 execution-test families.

Each family is a (name, seeds, make) triple: make(seed) returns the full
program source and the exact expected outcome (stdout bytes, stderr bytes,
exit status). The mirrors encode the 0.1 checked-arithmetic contract the
compiler implements: add/sub/mul panic with code 1 on overflow, div/rem
panic with code 2 on a zero divisor, shl/shr panic with code 3 when the
shift amount reaches the bit width; the shim turns panic N into exit
100+N with "panic N" on stderr.

Every family was authored against the live binary (the shapes were probed
end to end before the corpus was generated), and the arithmetic mirrors
were validated against the runtime probes: u32 subtraction underflow
panics after earlier output has already been produced, so mirrors track
statement order exactly.
"""

from __future__ import annotations

U32 = 0xFFFFFFFF


class TPanic(Exception):
    def __init__(self, code: int) -> None:
        super().__init__(f"panic {code}")
        self.code = code


def cadd(a: int, b: int) -> int:
    total = a + b
    if total > U32:
        raise TPanic(1)
    return total


def csub(a: int, b: int) -> int:
    if b > a:
        raise TPanic(1)
    return a - b


def cmul(a: int, b: int) -> int:
    total = a * b
    if total > U32:
        raise TPanic(1)
    return total


def cdiv(a: int, b: int) -> int:
    if b == 0:
        raise TPanic(2)
    return a // b


def crem(a: int, b: int) -> int:
    if b == 0:
        raise TPanic(2)
    return a % b


def cshl(a: int, b: int) -> int:
    if b >= 32:
        raise TPanic(3)
    return (a << b) & U32


def cshr(a: int, b: int) -> int:
    if b >= 32:
        raise TPanic(3)
    return a >> b


PRELUDE = """extern fn tty_write_char(c: u32) -> u32 effects { panic };

fn print_u32(v: u32) -> u32 effects { panic } {
    if (v < 10_u32) {
        return tty_write_char(48_u32 + v);
    }
    print_u32(v / 10_u32);
    return tty_write_char(48_u32 + (v % 10_u32));
}

fn print_line(v: u32) -> u32 effects { panic } {
    print_u32(v);
    return tty_write_char(10_u32);
}
"""


def program(body: str, decls: str = "") -> str:
    return PRELUDE + decls + "\nfn main() -> u32 effects { panic } {\n" + body + "}\n"


def expected(stdout: str, exit_code: int = 0, stderr: str = "") -> dict:
    return {"stdout": stdout, "exit": exit_code, "stderr": stderr}


def panicked(stdout: str, code: int) -> dict:
    return expected(stdout, 100 + code, f"panic {code}\n")


def mirror(body: str) -> dict:
    """Runs a family's Python mirror body; a TPanic becomes the panic shape."""
    out: list = []
    scope = {"out": out, "cadd": cadd, "csub": csub, "cmul": cmul,
             "cdiv": cdiv, "crem": crem, "cshl": cshl, "cshr": cshr}
    try:
        exec(body, scope)  # noqa: S102 - mirrors are authored, not inputs
    except TPanic as panic:
        # The mirror tracks statement order, so out already holds every
        # byte produced before the panicking statement.
        return panicked("".join(out), panic.code)
    return expected("".join(out))


FAMILIES: list = []


def family(name: str, seeds: int, make) -> None:
    FAMILIES.append((name, seeds, make))


# ---------------------------------------------------------------------------
# Printing and arithmetic
# ---------------------------------------------------------------------------

family("print_const", 10, lambda seed: (
    program(f"    print_line({(seed * 7919 + 104729) % 100000}_u32);\n    return 0_u32;\n"),
    expected(f"{(seed * 7919 + 104729) % 100000}\n")))


def _arith(seed: int, op: str, mirror_fn) -> tuple:
    a = (seed * 2654435761 + 12345) % 100000
    b = 3 + (seed % 37)
    return (program(f"    print_line({a}_u32 {op} {b}_u32);\n    return 0_u32;\n"),
            mirror(f"out.append(str({mirror_fn}({a}, {b})) + chr(10))"))


family("arith_add", 10, lambda seed: _arith(seed, "+", "cadd"))
family("arith_sub", 10, lambda seed: _arith(seed, "-", "csub"))
family("arith_mul", 10, lambda seed: _arith(seed, "*", "cmul"))
family("arith_div", 10, lambda seed: _arith(seed, "/", "cdiv"))
family("arith_rem", 10, lambda seed: _arith(seed, "%", "crem"))
family("arith_shl", 10, lambda seed: _arith(seed, "<<", "cshl"))
family("arith_shr", 10, lambda seed: _arith(seed, ">>", "cshr"))


def _mixed(seed: int) -> tuple:
    a, b, c, d = 17 + seed, 3 + seed % 5, 60 + seed % 9, 2 + seed % 3
    src = program(
        f"    let a: u32 = {a}_u32;\n"
        f"    let b: u32 = {b}_u32;\n"
        f"    let c: u32 = {c}_u32;\n"
        f"    let d: u32 = {d}_u32;\n"
        f"    print_line(((a + b) * (c - a)) / d + (b % d));\n"
        f"    return 0_u32;\n")
    py = (f"v = cdiv(cmul(cadd({a}, {b}), csub({c}, {a})), {d}) + crem({b}, {d});"
          f"out.append(str(v) + chr(10))")
    return src, mirror(py)


family("mixed_parens", 10, _mixed)


def _deep(seed: int) -> tuple:
    v = 2 + seed % 7
    src = program(
        f"    print_line(((((({v}_u32 + 1_u32) * 3_u32) + 2_u32) * 2_u32) + {v}_u32) / 3_u32);\n"
        f"    return 0_u32;\n")
    py = (f"v = cdiv(cadd(cmul(cadd(cmul(cadd({v}, 1), 3), 2), 2), {v}), 3);"
          f"out.append(str(v) + chr(10))")
    return src, mirror(py)


family("deep_expr", 10, _deep)

# ---------------------------------------------------------------------------
# Checked-panic rows (statement order matters: earlier prints flush first)
# ---------------------------------------------------------------------------

family("panic_add_overflow", 10, lambda seed: (
    program(f"    print_line({seed + 3}_u32);\n    print_line(4294967295_u32 + {1 + seed}_u32);\n    return 0_u32;\n"),
    panicked(f"{seed + 3}\n", 1)))

family("panic_sub_underflow", 10, lambda seed: (
    program(f"    print_line({seed + 1}_u32);\n    print_line({seed % 5}_u32 - {10 + seed}_u32);\n    return 0_u32;\n"),
    panicked(f"{seed + 1}\n", 1)))

family("panic_mul_overflow", 10, lambda seed: (
    program(f"    print_line({seed}_u32);\n    print_line(4294967295_u32 * {2 + seed}_u32);\n    return 0_u32;\n"),
    panicked(f"{seed}\n", 1)))

family("panic_div_zero", 10, lambda seed: (
    program(f"    print_line({seed + 7}_u32);\n    print_line({100 + seed}_u32 / 0_u32);\n    return 0_u32;\n"),
    panicked(f"{seed + 7}\n", 2)))

family("panic_rem_zero", 10, lambda seed: (
    program(f"    print_line({seed + 11}_u32);\n    print_line({90 + seed}_u32 % 0_u32);\n    return 0_u32;\n"),
    panicked(f"{seed + 11}\n", 2)))

family("panic_shl_excess", 10, lambda seed: (
    program(f"    print_line({seed + 2}_u32);\n    print_line(1_u32 << {32 + seed % 9}_u32);\n    return 0_u32;\n"),
    panicked(f"{seed + 2}\n", 3)))

family("panic_shr_excess", 10, lambda seed: (
    program(f"    print_line({seed + 5}_u32);\n    print_line(1024_u32 >> {33 + seed % 7}_u32);\n    return 0_u32;\n"),
    panicked(f"{seed + 5}\n", 3)))

# ---------------------------------------------------------------------------
# Comparisons and boolean logic
# ---------------------------------------------------------------------------


def _cmp_chain(seed: int) -> tuple:
    a, b = 5 + seed % 11, 3 + seed % 13
    ops = [("<", lambda x, y: x < y), (">", lambda x, y: x > y),
           ("<=", lambda x, y: x <= y), (">=", lambda x, y: x >= y),
           ("==", lambda x, y: x == y), ("!=", lambda x, y: x != y)]
    lines = [f"    let a: u32 = {a}_u32;\n    let b: u32 = {b}_u32;\n"]
    out = []
    for op, fn in ops:
        lines.append(f"    if (a {op} b) {{ print_line(1_u32); }} else {{ print_line(0_u32); }}\n")
        out.append("1\n" if fn(a, b) else "0\n")
    lines.append("    return 0_u32;\n")
    return program("".join(lines)), expected("".join(out))


family("cmp_chain", 10, _cmp_chain)


def _bool_logic(seed: int) -> tuple:
    a, b = 8 + seed % 4, 5 + seed % 6
    first = 1 if (a > b and a != b) else 0
    second = 1 if (a < b or b == 5) else 0
    third = 1 if (not (a == b)) else 0
    src = program(
        f"    let a: u32 = {a}_u32;\n"
        f"    let b: u32 = {b}_u32;\n"
        f"    let flag: bool = a == b;\n"
        f"    if (a > b && a != b) {{ print_line(1_u32); }} else {{ print_line(0_u32); }}\n"
        f"    if (a < b || b == 5_u32) {{ print_line(1_u32); }} else {{ print_line(0_u32); }}\n"
        f"    if (!flag) {{ print_line(1_u32); }} else {{ print_line(0_u32); }}\n"
        f"    return 0_u32;\n")
    return src, expected(f"{first}\n{second}\n{third}\n")


family("bool_logic", 10, _bool_logic)


def _classify(seed: int) -> tuple:
    v = (seed * 37) % 100
    if v < 30:
        bucket = 1
    elif v < 70:
        bucket = 2
    else:
        bucket = 3
    src = program(
        f"    let v: u32 = {v}_u32;\n"
        f"    if (v < 30_u32) {{\n"
        f"        print_line(1_u32);\n"
        f"    }} else {{\n"
        f"        if (v < 70_u32) {{\n"
        f"            print_line(2_u32);\n"
        f"        }} else {{\n"
        f"            print_line(3_u32);\n"
        f"        }}\n"
        f"    }}\n"
        f"    return 0_u32;\n")
    return src, expected(f"{bucket}\n")


family("if_else_classify", 10, _classify)


def _if_nested(seed: int) -> tuple:
    a, b, c = 3 + seed % 4, 2 + seed % 3, 1 + seed % 2
    hit = 1 if a > b else 0
    inner = 2 if (a > b and b > c) else (3 if a > b else 4)
    src = program(
        f"    let a: u32 = {a}_u32;\n"
        f"    let b: u32 = {b}_u32;\n"
        f"    let c: u32 = {c}_u32;\n"
        f"    if (a > b) {{\n"
        f"        if (b > c) {{ print_line(2_u32); }} else {{ print_line(3_u32); }}\n"
        f"    }} else {{\n"
        f"        print_line(4_u32);\n"
        f"    }}\n"
        f"    return 0_u32;\n")
    return src, expected(f"{hit and inner}\n" if a > b else "4\n")


family("if_nested", 10, _if_nested)

# ---------------------------------------------------------------------------
# Loops
# ---------------------------------------------------------------------------


def _while_countdown(seed: int) -> tuple:
    n = 3 + seed % 9
    src = program(
        f"    let mut i: u32 = {n}_u32;\n"
        f"    let mut steps: u32 = 0_u32;\n"
        f"    while (i > 0_u32) {{\n"
        f"        i = i - 1_u32;\n"
        f"        steps = steps + 1_u32;\n"
        f"    }}\n"
        f"    print_line(i);\n"
        f"    print_line(steps);\n"
        f"    return 0_u32;\n")
    return src, expected(f"0\n{n}\n")


family("while_countdown", 10, _while_countdown)


def _while_accum(seed: int) -> tuple:
    n = 5 + seed % 20
    src = program(
        f"    let mut i: u32 = 1_u32;\n"
        f"    let mut total: u32 = 0_u32;\n"
        f"    while (i <= {n}_u32) {{\n"
        f"        total = total + i;\n"
        f"        i = i + 1_u32;\n"
        f"    }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{n * (n + 1) // 2}\n")


family("while_accum", 10, _while_accum)


def _while_nested(seed: int) -> tuple:
    rows, cols = 2 + seed % 4, 3 + seed % 5
    total = sum(i * j for i in range(rows) for j in range(cols))
    src = program(
        f"    let mut i: u32 = 0_u32;\n"
        f"    let mut total: u32 = 0_u32;\n"
        f"    while (i < {rows}_u32) {{\n"
        f"        let mut j: u32 = 0_u32;\n"
        f"        while (j < {cols}_u32) {{\n"
        f"            total = total + (i * j);\n"
        f"            j = j + 1_u32;\n"
        f"        }}\n"
        f"        i = i + 1_u32;\n"
        f"    }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{total}\n")


family("while_nested", 10, _while_nested)


def _while_diamond(seed: int) -> tuple:
    n = 6 + seed % 8
    total = 0
    for i in range(n + 1):
        if i % 2 == 0:
            total += i
        else:
            total += 1
    src = program(
        f"    let mut i: u32 = 0_u32;\n"
        f"    let mut total: u32 = 0_u32;\n"
        f"    while (i <= {n}_u32) {{\n"
        f"        if (i % 2_u32 == 0_u32) {{\n"
        f"            total = total + i;\n"
        f"        }} else {{\n"
        f"            total = total + 1_u32;\n"
        f"        }}\n"
        f"        i = i + 1_u32;\n"
        f"    }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{total}\n")


family("while_diamond", 10, _while_diamond)


def _loop_break(seed: int) -> tuple:
    n = 2 + seed % 6
    src = program(
        f"    let mut i: u32 = 0_u32;\n"
        f"    loop {{\n"
        f"        i = i + 1_u32;\n"
        f"        if (i > {n}_u32) {{ break; }}\n"
        f"    }}\n"
        f"    print_line(i);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{n + 1}\n")


family("loop_break", 10, _loop_break)


def _loop_nested_break(seed: int) -> tuple:
    outer = 2 + seed % 4
    src = program(
        f"    let mut i: u32 = 0_u32;\n"
        f"    let mut hits: u32 = 0_u32;\n"
        f"    while (i < {outer}_u32) {{\n"
        f"        let mut j: u32 = 0_u32;\n"
        f"        loop {{\n"
        f"            j = j + 1_u32;\n"
        f"            if (j > 2_u32) {{ break; }}\n"
        f"            hits = hits + 1_u32;\n"
        f"        }}\n"
        f"        i = i + 1_u32;\n"
        f"    }}\n"
        f"    print_line(hits);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{outer * 2}\n")


family("loop_nested_break", 10, _loop_nested_break)


def _loop_continue(seed: int) -> tuple:
    limit = 8 + seed % 5
    total = sum(i for i in range(1, limit + 1) if i % 2 == 1)
    src = program(
        f"    let mut i: u32 = 0_u32;\n"
        f"    let mut total: u32 = 0_u32;\n"
        f"    loop {{\n"
        f"        i = i + 1_u32;\n"
        f"        if (i > {limit}_u32) {{ break; }}\n"
        f"        if (i % 2_u32 == 0_u32) {{ continue; }}\n"
        f"        total = total + i;\n"
        f"    }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{total}\n")


family("loop_continue", 10, _loop_continue)


def _for_bare(seed: int) -> tuple:
    n = 4 + seed % 12
    src = program(
        f"    let mut total: u32 = 0_u32;\n"
        f"    for i in {n}_u32 {{ total = total + i; }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{n * (n - 1) // 2}\n")


family("for_bare", 10, _for_bare)


def _for_inclusive(seed: int) -> tuple:
    n = 3 + seed % 10
    src = program(
        f"    let mut total: u32 = 0_u32;\n"
        f"    for i in 0_u32..={n}_u32 {{ total = total + i; }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{n * (n + 1) // 2}\n")


family("for_inclusive", 10, _for_inclusive)


def _for_exclusive(seed: int) -> tuple:
    a, b = 2 + seed % 5, 8 + seed % 9
    src = program(
        f"    let mut total: u32 = 0_u32;\n"
        f"    for i in {a}_u32..{b}_u32 {{ total = total + i; }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{sum(range(a, b))}\n")


family("for_exclusive", 10, _for_exclusive)


def _for_continue(seed: int) -> tuple:
    n, m = 9 + seed % 6, 3
    total = sum(i for i in range(0, n + 1) if i % m != 0)
    src = program(
        f"    let mut total: u32 = 0_u32;\n"
        f"    for i in 0_u32..={n}_u32 {{\n"
        f"        if (i % {m}_u32 == 0_u32) {{ continue; }}\n"
        f"        total = total + i;\n"
        f"    }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{total}\n")


family("for_continue", 10, _for_continue)


def _for_nested(seed: int) -> tuple:
    rows, cols = 3 + seed % 3, 4 + seed % 4
    total = sum(i * j for i in range(rows) for j in range(cols))
    src = program(
        f"    let mut total: u32 = 0_u32;\n"
        f"    for i in {rows}_u32 {{\n"
        f"        for j in {cols}_u32 {{ total = total + (i * j); }}\n"
        f"    }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{total}\n")


family("for_nested", 10, _for_nested)

# ---------------------------------------------------------------------------
# Functions and recursion
# ---------------------------------------------------------------------------

ADD_DECLS = """fn add3(a: u32, b: u32, c: u32) -> u32 effects { panic } {
    return a + b + c;
}

fn wrap(v: u32) -> u32 effects { panic } {
    return add3(v, 1_u32, 2_u32);
}
"""

family("fn_call_chain", 10, lambda seed: (
    program(f"    print_line(wrap(wrap(wrap({seed + 1}_u32))));\n    return 0_u32;\n", ADD_DECLS),
    expected(f"{seed + 10}\n")))

SUM6 = """fn sum6(a: u32, b: u32, c: u32, d: u32, e: u32, f: u32) -> u32 effects { panic } {
    return ((((a + b) + c) + d) + e) + f;
}
"""

family("fn_multi_params", 10, lambda seed: (
    program(f"    print_line(sum6({seed + 1}_u32, {seed + 2}_u32, {seed + 3}_u32, "
            f"{seed + 4}_u32, {seed + 5}_u32, {seed + 6}_u32));\n    return 0_u32;\n", SUM6),
    expected(f"{6 * seed + 21}\n")))

FACT = """fn fact(n: u32) -> u32 effects { panic } {
    if (n < 2_u32) { return 1_u32; }
    return n * fact(n - 1_u32);
}
"""

family("fn_recursion_fact", 10, lambda seed: (
    program(f"    print_line(fact({1 + seed % 10}_u32));\n    return 0_u32;\n", FACT),
    expected(f"{__import__('math').factorial(1 + seed % 10)}\n")))

FIB = """fn fib(n: u32) -> u32 effects { panic } {
    if (n < 2_u32) { return n; }
    return fib(n - 1_u32) + fib(n - 2_u32);
}
"""

def _fib(seed: int) -> tuple:
    n = 5 + seed % 15

    def fib(k: int) -> int:
        a, b = 0, 1
        for _ in range(k):
            a, b = b, a + b
        return a

    return (program(f"    print_line(fib({n}_u32));\n    return 0_u32;\n", FIB),
            expected(f"{fib(n)}\n"))


family("fn_recursion_fib", 10, _fib)

GCD = """fn gcd(a: u32, b: u32) -> u32 effects { panic } {
    if (b == 0_u32) { return a; }
    return gcd(b, a % b);
}
"""

family("fn_recursion_gcd", 10, lambda seed: (
    program(f"    print_line(gcd({12 * (seed + 2)}_u32, {18 * (seed + 1)}_u32));\n    return 0_u32;\n", GCD),
    expected(f"{__import__('math').gcd(12 * (seed + 2), 18 * (seed + 1))}\n")))

# ---------------------------------------------------------------------------
# Mutation, exit codes, multi-print, externs
# ---------------------------------------------------------------------------


def _mut_chain(seed: int) -> tuple:
    steps = 30
    lines = [f"    let mut a: u32 = {seed}_u32;\n"]
    for _ in range(steps):
        lines.append("    a = a + 1_u32;\n")
    lines.append("    print_line(a);\n    return 0_u32;\n")
    return program("".join(lines)), expected(f"{seed + steps}\n")


family("mut_chain", 10, _mut_chain)

family("exit_code_value", 10, lambda seed: (
    program(f"    return {2 + (seed * 9) % 97}_u32;\n"),
    expected("", 2 + (seed * 9) % 97)))


def _print_multi(seed: int) -> tuple:
    a, b = seed + 3, seed * 17
    src = program(
        f"    print_line({a}_u32);\n"
        f"    print_line({b}_u32);\n"
        f"    print_line({a + b}_u32);\n"
        f"    print_line({a * 2}_u32);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{a}\n{b}\n{a + b}\n{a * 2}\n")


family("print_multi", 10, _print_multi)

family("extern_roundtrip", 10, lambda seed: (
    program(f"    let v: u32 = tty_write_char({65 + seed % 26}_u32);\n"
            f"    print_line(v);\n    return 0_u32;\n"),
    expected(f"{chr(65 + seed % 26)}{65 + seed % 26}\n")))

# ---------------------------------------------------------------------------
# Structs: read, mutate, copy semantics, whole re-assign, owned drop
# ---------------------------------------------------------------------------

COPY_STRUCT = "#[copy]\nstruct P { x: u32, y: u32 }\n"


def _struct_read(seed: int) -> tuple:
    x, y = seed + 1, seed * 3 + 7
    src = program(
        f"    let p: P = P {{ x: {x}_u32, y: {y}_u32 }};\n"
        f"    print_line(p.x);\n"
        f"    print_line(p.y);\n"
        f"    return 0_u32;\n", COPY_STRUCT)
    return src, expected(f"{x}\n{y}\n")


family("struct_read", 10, _struct_read)


def _struct_mutate(seed: int) -> tuple:
    x, k = seed + 2, 10 + seed
    src = program(
        f"    let mut p: P = P {{ x: {x}_u32, y: 0_u32 }};\n"
        f"    p.x = p.x + {k}_u32;\n"
        f"    p.y = {k + 1}_u32;\n"
        f"    print_line(p.x);\n"
        f"    print_line(p.y);\n"
        f"    return 0_u32;\n", COPY_STRUCT)
    return src, expected(f"{x + k}\n{k + 1}\n")


family("struct_mutate", 10, _struct_mutate)


def _struct_copy_semantics(seed: int) -> tuple:
    x, k = seed + 4, 5 + seed % 7
    src = program(
        f"    let p1: P = P {{ x: {x}_u32, y: 1_u32 }};\n"
        f"    let mut p2: P = p1;\n"
        f"    p2.x = p2.x + {k}_u32;\n"
        f"    print_line(p1.x);\n"
        f"    print_line(p2.x);\n"
        f"    return 0_u32;\n", COPY_STRUCT)
    return src, expected(f"{x}\n{x + k}\n")


family("struct_copy_semantics", 10, _struct_copy_semantics)


def _struct_reassign(seed: int) -> tuple:
    x, z = seed + 6, seed * 2 + 9
    src = program(
        f"    let mut p: P = P {{ x: {x}_u32, y: 2_u32 }};\n"
        f"    print_line(p.x);\n"
        f"    p = P {{ x: {z}_u32, y: 3_u32 }};\n"
        f"    print_line(p.x);\n"
        f"    print_line(p.y);\n"
        f"    return 0_u32;\n", COPY_STRUCT)
    return src, expected(f"{x}\n{z}\n3\n")


family("struct_whole_reassign", 10, _struct_reassign)

OWNED_STRUCT = "struct O { v: u32 }\n"


def _struct_owned_drop(seed: int) -> tuple:
    v = seed + 9
    src = program(
        f"    let o: O = O {{ v: {v}_u32 }};\n"
        f"    print_line(o.v);\n"
        f"    drop(o);\n"
        f"    return 0_u32;\n", OWNED_STRUCT)
    return src, expected(f"{v}\n")


family("struct_owned_drop", 10, _struct_owned_drop)

# ---------------------------------------------------------------------------
# Enums and match
# ---------------------------------------------------------------------------

ENUM_DECL = "enum Color { Red, Green, Blue }\n"
PICK = """fn pick(c: Color) -> u32 effects { panic } {
    let r: u32 = match c {
        Color::Red => { 1_u32 }
        Color::Green => { 2_u32 }
        Color::Blue => { 3_u32 }
    };
    drop(c);
    return r;
}
"""

family("enum_match", 10, lambda seed: (
    program(f"    print_line(pick(Color::{'Red' if seed % 3 == 0 else 'Green' if seed % 3 == 1 else 'Blue'}));\n"
            f"    return 0_u32;\n", ENUM_DECL + PICK),
    expected(f"{1 + seed % 3}\n")))

# ---------------------------------------------------------------------------
# Pointers
# ---------------------------------------------------------------------------


def _ref_write_mut(seed: int) -> tuple:
    # 0.2.1 surface: &mut x forms an exclusive mutable reference
    # (TTH-003 7.2); writes and reads go through *r with no unsafe block.
    a, b = seed + 11, seed * 5 + 3
    src = program(
        f"    let mut x: u32 = {a}_u32;\n"
        f"    let r: &mut u32 = &mut x;\n"
        f"    *r = {b}_u32;\n"
        f"    print_line(*r);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{b}\n")


family("ref_write_mut", 10, _ref_write_mut)


def _ref_two_cells(seed: int) -> tuple:
    # 0.2.1 surface: two independent mutable borrows of two distinct
    # bindings, writes and reads through *r — no unsafe anywhere.
    a, b = seed + 3, seed + 20
    src = program(
        f"    let mut x: u32 = {a}_u32;\n"
        f"    let mut y: u32 = {b}_u32;\n"
        f"    let rx: &mut u32 = &mut x;\n"
        f"    let ry: &mut u32 = &mut y;\n"
        f"    *rx = {b}_u32;\n"
        f"    *ry = {a}_u32;\n"
        f"    print_line(*rx);\n"
        f"    print_line(*ry);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{b}\n{a}\n")


family("ref_two_cells", 10, _ref_two_cells)


def _ref_read_shared(seed: int) -> tuple:
    # 0.2.1 surface: &x forms a shared reference (TTH-003 7.1) and *r
    # reads through it safely — no unsafe block, no raw pointer.
    a = seed * 13 + 5
    src = program(
        f"    let x: u32 = {a}_u32;\n"
        f"    let r: &u32 = &x;\n"
        f"    print_line(*r);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{a}\n")


family("ref_read_shared", 10, _ref_read_shared)

# ---------------------------------------------------------------------------
# Tuples, arrays, and the aggregate ABI (the constructs this wave added)
# ---------------------------------------------------------------------------


def _tuple_index(seed: int) -> tuple:
    a, b = seed + 3, seed * 7 + 1
    src = program(
        f"    let t: (u32, u32) = ({a}_u32, {b}_u32);\n"
        f"    print_line(t[0_u32]);\n"
        f"    print_line(t[1_u32]);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{a}\n{b}\n")


family("tuple_index", 9, _tuple_index)


def _tuple_param(seed: int) -> tuple:
    a, b = 10 + seed, 20 + seed * 3
    decls = """fn sum2(t: (u32, u32)) -> u32 effects { panic } {
    return t[0_u32] + t[1_u32];
}
"""
    src = program(
        f"    print_line(sum2(({a}_u32, {b}_u32)));\n"
        f"    return 0_u32;\n", decls)
    return src, expected(f"{a + b}\n")


family("tuple_param", 9, _tuple_param)


def _tuple_return(seed: int) -> tuple:
    a, b = seed + 5, 60 + seed
    decls = f"""fn pair(a: u32, b: u32) -> (u32, u32) effects {{ panic }} {{
    return (a, b);
}}
"""
    src = program(
        f"    let p: (u32, u32) = pair({a}_u32, {b}_u32);\n"
        f"    print_line(p[0_u32]);\n"
        f"    print_line(p[1_u32]);\n"
        f"    return 0_u32;\n", decls)
    return src, expected(f"{a}\n{b}\n")


family("tuple_return", 9, _tuple_return)


def _tuple_mixed(seed: int) -> tuple:
    # (u32, u64, u32) pins the aligned layout: the u64 member sits at
    # offset 8, the trailing u32 at 16.
    a, big, c = seed + 1, (seed + 2) * 1000000000000, seed + 4
    src = program(
        f"    let t: (u32, u64, u32) = ({a}_u32, {big}_u64, {c}_u32);\n"
        f"    print_line(t[0_u32] + t[2_u32]);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{a + c}\n")


family("tuple_mixed", 9, _tuple_mixed)


def _array_index(seed: int) -> tuple:
    x, y, z = seed + 2, seed * 5 + 3, seed * 11 + 7
    src = program(
        f"    let a: [u32; 3_u32] = [{x}_u32, {y}_u32, {z}_u32];\n"
        f"    print_line(a[0_u32]);\n"
        f"    print_line(a[1_u32]);\n"
        f"    print_line(a[2_u32]);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{x}\n{y}\n{z}\n")


family("array_index", 9, _array_index)


def _array_sum_loop(seed: int) -> tuple:
    length = 3 + seed % 5
    values = [(seed + i) * (i + 2) for i in range(length)]
    elems = ", ".join(f"{v}_u32" for v in values)
    src = program(
        f"    let a: [u32; {length}_u32] = [{elems}];\n"
        f"    let mut total: u32 = 0_u32;\n"
        f"    for i in {length}_u32 {{ total = total + a[i]; }}\n"
        f"    print_line(total);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{sum(values)}\n")


family("array_sum_loop", 9, _array_sum_loop)


def _array_assign(seed: int) -> tuple:
    v = 40 + seed
    src = program(
        f"    let mut a: [u32; 3_u32] = [1_u32, 1_u32, 1_u32];\n"
        f"    a[1_u32] = {v}_u32;\n"
        f"    print_line(a[0_u32] + a[1_u32] + a[2_u32]);\n"
        f"    return 0_u32;\n")
    return src, expected(f"{v + 2}\n")


family("array_assign", 9, _array_assign)


def _array_param(seed: int) -> tuple:
    x, y, z = seed + 4, seed + 9, seed + 14
    decls = """fn total3(a: [u32; 3_u32]) -> u32 effects { panic } {
    return (a[0_u32] + a[1_u32]) + a[2_u32];
}
"""
    src = program(
        f"    print_line(total3([{x}_u32, {y}_u32, {z}_u32]));\n"
        f"    return 0_u32;\n", decls)
    return src, expected(f"{x + y + z}\n")


family("array_param", 9, _array_param)


def _array_bounds_panic(seed: int) -> tuple:
    # The index equals the length at the third iteration: the first two
    # loads succeed and print, then the trap-first bounds check fires with
    # panic reason 4 (exit 104, "panic 4" on stderr).
    src = program(
        f"    print_line({seed + 1}_u32);\n"
        f"    print_line({seed + 2}_u32);\n"
        f"    let a: [u32; 2_u32] = [1_u32, 2_u32];\n"
        f"    print_line(a[2_u32]);\n"
        f"    return 0_u32;\n")
    return src, panicked(f"{seed + 1}\n{seed + 2}\n", 4)


family("array_bounds_panic", 9, _array_bounds_panic)


def _array_runtime_bounds(seed: int) -> tuple:
    # A runtime index that walks one step past the end: the bounds trap
    # fires before the scaled load can read outside the aggregate.
    src = program(
        f"    let a: [u32; 2_u32] = [3_u32, 4_u32];\n"
        f"    let mut i: u32 = 0_u32;\n"
        f"    let mut total: u32 = 0_u32;\n"
        f"    while (i <= 2_u32) {{\n"
        f"        total = total + a[i];\n"
        f"        i = i + 1_u32;\n"
        f"    }}\n"
        f"    return total;\n")
    return src, panicked("", 4)


family("array_runtime_bounds", 9, _array_runtime_bounds)


def _struct_param_value(seed: int) -> tuple:
    v = seed + 6
    decls = """#[copy]
struct S { v: u32 }

fn get(s: S) -> u32 effects { panic } {
    return s.v;
}
"""
    src = program(
        f"    print_line(get(S {{ v: {v}_u32 }}));\n"
        f"    return 0_u32;\n", decls)
    return src, expected(f"{v}\n")


family("struct_param_value", 9, _struct_param_value)


def _struct_return_value(seed: int) -> tuple:
    v = seed * 9 + 2
    decls = """#[copy]
struct S { v: u32 }

fn make(v: u32) -> S effects { panic } {
    return S { v: v };
}
"""
    src = program(
        f"    let s: S = make({v}_u32);\n"
        f"    print_line(s.v);\n"
        f"    return 0_u32;\n", decls)
    return src, expected(f"{v}\n")


family("struct_return_value", 9, _struct_return_value)


# ---------------------------------------------------------------------------
# Payload enums: tagged construction, discriminant matches, payload bindings
# ---------------------------------------------------------------------------

OPT_DECL = "enum Opt { None, Some(u32) }\n"

UNWRAP = """fn unwrap_or(o: Opt, fallback: u32) -> u32 effects { panic } {
    let r: u32 = match o {
        Opt::None => { fallback }
        Opt::Some(v) => { v + 1_u32 }
    };
    drop(o);
    return r;
}
"""


def _enum_payload_some(seed: int) -> tuple:
    v = 30 + seed * 3
    src = program(
        f"    print_line(unwrap_or(Opt::Some({v}_u32), 0_u32));\n"
        f"    return 0_u32;\n", OPT_DECL + UNWRAP)
    return src, expected(f"{v + 1}\n")


family("enum_payload_some", 9, _enum_payload_some)


def _enum_payload_none(seed: int) -> tuple:
    fallback = 7 + seed
    src = program(
        f"    print_line(unwrap_or(Opt::None, {fallback}_u32));\n"
        f"    return 0_u32;\n", OPT_DECL + UNWRAP)
    return src, expected(f"{fallback}\n")


family("enum_payload_none", 9, _enum_payload_none)


def _enum_payload_match_local(seed: int) -> tuple:
    # An owned local: construct, match, drop — the full ownership shape.
    v = seed + 11
    src = program(
        f"    let o: Opt = Opt::Some({v}_u32);\n"
        f"    let r: u32 = match o {{\n"
        f"        Opt::None => {{ 0_u32 }}\n"
        f"        Opt::Some(x) => {{ x * 2_u32 }}\n"
        f"    }};\n"
        f"    drop(o);\n"
        f"    print_line(r);\n"
        f"    return 0_u32;\n", OPT_DECL)
    return src, expected(f"{v * 2}\n")


family("enum_payload_match_local", 9, _enum_payload_match_local)


MAKE_OPT = """fn make(v: u32) -> Opt effects { panic } {
    return Opt::Some(v);
}
"""


def _enum_payload_return(seed: int) -> tuple:
    v = seed * 8 + 3
    src = program(
        f"    let o: Opt = make({v}_u32);\n"
        f"    let r: u32 = match o {{\n"
        f"        Opt::None => {{ 1_u32 }}\n"
        f"        Opt::Some(x) => {{ x }}\n"
        f"    }};\n"
        f"    drop(o);\n"
        f"    print_line(r);\n"
        f"    return 0_u32;\n", OPT_DECL + MAKE_OPT)
    return src, expected(f"{v}\n")


family("enum_payload_return", 9, _enum_payload_return)


def _enum_payload_guard(seed: int) -> tuple:
    # A guarded arm: Some(x) with a threshold guard — values above the
    # threshold take the guarded arm, the rest fall through.
    v = seed * 400 + 20
    arm = v + 1 if v > 1000 else v
    src = program(
        f"    let o: Opt = Opt::Some({v}_u32);\n"
        f"    let r: u32 = match o {{\n"
        f"        Opt::None => {{ 0_u32 }}\n"
        f"        Opt::Some(x) if (x > 1000_u32) => {{ x + 1_u32 }}\n"
        f"        Opt::Some(x) => {{ x }}\n"
        f"    }};\n"
        f"    drop(o);\n"
        f"    print_line(r);\n"
        f"    return 0_u32;\n", OPT_DECL)
    return src, expected(f"{arm}\n")


family("enum_payload_guard", 9, _enum_payload_guard)


# ---------------------------------------------------------------------------
# Function pointers and closures (the constructs this wave added)
# ---------------------------------------------------------------------------

ADD_SUB = """fn add(a: u32, b: u32) -> u32 effects { panic } {
    return a + b;
}

fn sub(a: u32, b: u32) -> u32 effects { panic } {
    return a - b;
}
"""


def _fnptr_value(seed: int) -> tuple:
    a, b = seed + 10, seed + 3
    src = program(
        f"    let f: fn(u32, u32) -> u32 effects {{ panic }} = add;\n"
        f"    print_line(f({a}_u32, {b}_u32));\n"
        f"    return 0_u32;\n", ADD_SUB)
    return src, expected(f"{a + b}\n")


family("fnptr_value", 9, _fnptr_value)


def _fnptr_reassign(seed: int) -> tuple:
    a, b = 40 + seed, seed + 6
    src = program(
        f"    let mut f: fn(u32, u32) -> u32 effects {{ panic }} = add;\n"
        f"    print_line(f({a}_u32, {b}_u32));\n"
        f"    f = sub;\n"
        f"    print_line(f({a}_u32, {b}_u32));\n"
        f"    return 0_u32;\n", ADD_SUB)
    return src, expected(f"{a + b}\n{a - b}\n")


family("fnptr_reassign", 9, _fnptr_reassign)


APPLY = """fn apply(f: fn(u32, u32) -> u32 effects { panic }, a: u32, b: u32) -> u32 effects { panic } {
    return f(a, b);
}
"""


def _fnptr_param(seed: int) -> tuple:
    # a stays above b so the checked sub never underflows.
    a, b = seed * 3 + 12, seed + 5
    src = program(
        f"    print_line(apply(add, {a}_u32, {b}_u32));\n"
        f"    print_line(apply(sub, {a}_u32, {b}_u32));\n"
        f"    return 0_u32;\n", ADD_SUB + APPLY)
    return src, expected(f"{a + b}\n{a - b}\n")


family("fnptr_param", 9, _fnptr_param)


def _closure_value(seed: int) -> tuple:
    v = seed * 7 + 1
    src = program(
        f"    let f: fn() -> u32 effects {{ panic }} = || {v}_u32 + 1_u32;\n"
        f"    print_line(f());\n"
        f"    let g: fn() -> u32 effects {{ panic }} = || {v}_u32 * 2_u32;\n"
        f"    print_line(g());\n"
        f"    return 0_u32;\n")
    return src, expected(f"{v + 1}\n{v * 2}\n")


family("closure_value", 9, _closure_value)


def _closure_capture_gate(seed: int) -> tuple:
    # Capturing closures gate honestly (no env-carrying value shape).
    src = ("extern fn tty_write_char(c: u32) -> u32 effects { panic };\n"
           "fn main() -> u32 effects { panic } {\n"
           f"    let v: u32 = {seed + 1}_u32;\n"
           "    let f: fn() -> u32 effects { panic } = || v + 1_u32;\n"
           "    return 0_u32;\n"
           "}\n")
    return src, {"mode": "compile-fail", "diag": "construct cannot be lowered"}


family("closure_capture_gate", 3, _closure_capture_gate)


# ---------------------------------------------------------------------------
# 0.2 surface: multi-payload variants, variant-let, value-base indexing
# ---------------------------------------------------------------------------

PAIR_DECL = "enum P { Pair(u32, u32), Empty }\n"

PAIR_ADD = """fn pair_sum(p: P) -> u32 effects { panic } {
    let r: u32 = match p {
        P::Pair(a, b) => { a + b }
        P::Empty => { 0_u32 }
    };
    drop(p);
    return r;
}
"""


def _enum_multi_payload(seed: int) -> tuple:
    a, b = seed + 3, seed * 10 + 2
    src = program(
        f"    print_line(pair_sum(P::Pair({a}_u32, {b}_u32)));\n"
        f"    print_line(pair_sum(P::Empty));\n"
        f"    return 0_u32;\n", PAIR_DECL + PAIR_ADD)
    return src, expected(f"{a + b}\n0\n")


family("enum_multi_payload", 9, _enum_multi_payload)


def _enum_variant_let(seed: int) -> tuple:
    # A payload-less variant value bound directly (pins the qualified-path
    # place fix: the let moves nothing).
    v = seed + 1
    src = program(
        f"    let e: P = P::Empty;\n"
        f"    let r: u32 = match e {{\n"
        f"        P::Pair(a, b) => {{ a + b }}\n"
        f"        P::Empty => {{ {v}_u32 }}\n"
        f"    }};\n"
        f"    drop(e);\n"
        f"    print_line(r);\n"
        f"    return 0_u32;\n", PAIR_DECL)
    return src, expected(f"{v}\n")


family("enum_variant_let", 9, _enum_variant_let)


MAKE_PAIR2 = """fn make() -> (u32, u32) effects { panic } {
    return (11_u32, 12_u32);
}
"""


def _value_base_index(seed: int) -> tuple:
    v = seed + 2
    src = program(
        f"    let p: (u32, u32) = make();\n"
        f"    print_line(make()[0_u32] + p[1_u32] + {v}_u32);\n"
        f"    return 0_u32;\n", MAKE_PAIR2)
    return src, expected(f"{11 + 12 + v}\n")


family("value_base_index", 9, _value_base_index)


# ---------------------------------------------------------------------------
# Negative rows: honest diagnostics, no object, nonzero exit
# ---------------------------------------------------------------------------

NEGATIVES: list = []


def negative(name: str, variants: list, diag: str) -> None:
    NEGATIVES.append((name, variants, diag))




negative("neg_array_literal",
         ["fn main() -> u32 effects { panic } {\n    let a: [u32] = [1_u32, 2_u32, 3_u32];\n    return 0_u32;\n}\n"],
         "unsized")



# 0.2.1: &x forms a reference, so raw pointers arise only by explicit
# (unsafe) integer cast — and dereferencing one still demands unsafe.
negative("neg_deref_unsafe",
         ["fn main() -> u32 effects { panic } {\n"
          "    let p: *const u32 = 5_u32 as *const u32;\n"
          "    return *p;\n}\n"],
         "unsafe")

negative("neg_assign_immutable",
         ["fn main() -> u32 effects { panic } {\n    let x: u32 = 5_u32;\n    x = 6_u32;\n    return x;\n}\n"],
         "not declared mut")

negative("neg_shadowing",
         ["fn main() -> u32 effects { panic } {\n    let x: u32 = 5_u32;\n"
          "    if (x > 1_u32) { let x: u32 = 2_u32; }\n    return x;\n}\n"],
         "shadows")

negative("neg_owned_no_terminal",
         ["struct S { v: u32 }\n\nfn main() -> u32 effects { panic } {\n"
          "    let s: S = S { v: 1_u32 };\n    return s.v;\n}\n"],
         "terminal action")

negative("neg_parse_garbage",
         ["fn main( -> u32 {\n    return 0_u32\n}\n"],
         "parse")
