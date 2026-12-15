"""Seeded fuzzer for Tether 0.1 execution differential and robustness rows.

Two generators share this module:

gen_valid(seed) builds a normal-form program over u32 locals — plain
assignments, checked-overflow arithmetic, comparisons, if/else with
print-only arms (so the live variable state is branch-invariant and the
mirror stays exact), monotone while loops, for loops over constant bounds,
and print_line calls — and evaluates the identical statement list with the
checked-arithmetic mirrors from families.py at the same time. The program
and its expected output therefore come from one source of truth. A program
that happens to overflow, divide by zero, or shift too far is kept: its
expectation is the panic shape, exactly what the real binary must do.

gen_mutation(source, seed) produces robustness rows by truncating,
splicing, duplicating, or corrupting valid sources. The contract there is
weaker and honesty-focused: the compiler must exit without a signal and
without hanging, and if a mutated program still compiles, linking and
running it must not signal either.
"""

from __future__ import annotations

import operator
import random

from families import PRELUDE, TPanic, cadd, csub, cmul, cdiv, crem, cshl, cshr

OPS = [
    ("+", cadd), ("-", csub), ("*", cmul),
    ("/", cdiv), ("%", crem), ("<<", cshl), (">>", cshr),
]

CMP_FNS = {"<": operator.lt, ">": operator.gt, "<=": operator.le,
           ">=": operator.ge, "==": operator.eq, "!=": operator.ne}

CONST_POOL = [0, 1, 2, 3, 5, 7, 10, 13, 32, 100, 255, 1000, 65536]


def _operand(rng: random.Random, env: dict) -> tuple:
    """Returns (source text, current value) for a live var or a constant."""
    if env and rng.random() < 0.6:
        name, value = rng.choice(sorted(env.items()))
        return name, value
    value = rng.choice(CONST_POOL + [rng.randrange(0, 1 << 16),
                                     rng.randrange(0, 1 << 32)])
    return f"{value}_u32", value


def _stmts(rng: random.Random, env: dict, out: list, budget: list, lines: list) -> None:
    """Emits one statement into the shared lines list plus the mirror effect.

    Assignments update env through the checked mirrors (a trap raises
    TPanic, which gen_valid turns into the panic expectation); prints
    append to out immediately, so statement order is tracked exactly.
    The lines list is shared with the caller because a trap aborts the
    statement AFTER its source line exists — a local list would drop the
    panicking statement and leave the expectation describing a program
    the file never contained.
    """
    if budget[0] <= 0 or not env:
        return
    choice = rng.random()
    if choice < 0.30:
        # let with a constant or live-value initializer
        name = f"v{len(env) + 1}"
        rhs, value = _operand(rng, env)
        lines.append(f"    let mut {name}: u32 = {rhs};\n")
        env[name] = value
        budget[0] -= 1
    elif choice < 0.56:
        # plain assignment through a checked operator
        target = rng.choice(sorted(env))
        lhs, lval = _operand(rng, env)
        rhs, rval = _operand(rng, env)
        op, fn = rng.choice(OPS)
        lines.append(f"    {target} = {lhs} {op} {rhs};\n")
        env[target] = fn(lval, rval)
        budget[0] -= 1
    elif choice < 0.70:
        # if/else with print-only arms: the live state is branch-invariant,
        # so only the taken arm's prints enter the expectation.
        lhs, lval = _operand(rng, env)
        rhs, rval = _operand(rng, env)
        cmp_op = rng.choice(sorted(CMP_FNS))
        taken = CMP_FNS[cmp_op](lval, rval)
        lines.append(f"    if ({lhs} {cmp_op} {rhs}) {{\n")
        arm_taken = [rng.choice(sorted(env)) for _ in range(rng.randrange(0, 3))]
        for name in arm_taken:
            lines.append(f"        print_line({name});\n")
        lines.append("    } else {\n")
        arm_else = [rng.choice(sorted(env)) for _ in range(rng.randrange(0, 3))]
        for name in arm_else:
            lines.append(f"        print_line({name});\n")
        lines.append("    }\n")
        for name in (arm_taken if taken else arm_else):
            out.append(f"{env[name]}\n")
        budget[0] -= 2
    elif choice < 0.84:
        # monotone while loop: the walker is first pinned to a small value
        # (large u32 values would make the binary iterate billions of
        # times), then walks to a constant limit while one accumulator is
        # updated in the body; both updates go through the checked mirrors
        # so a mid-loop trap is mirrored exactly.
        var = rng.choice(sorted(env))
        start = rng.randrange(0, 50)
        lines.append(f"    {var} = {start}_u32;\n")
        env[var] = start
        limit = rng.choice([0, 1, 3, 7, 16, 100])
        step = rng.choice([1, 2, 3])
        direction = rng.choice(["down", "up"])
        body_candidates = [name for name in sorted(env) if name != var]
        if not body_candidates:
            # Only the walker exists: mint a distinct accumulator so the
            # body never aliases the walker. An aliased body composes both
            # updates onto one cell, and any body constant above the step
            # makes a down-walk grow forever (the binary would hang).
            body_var = f"v{len(env) + 1}"
            body_start = rng.choice([0, 1, 2, 7])
            lines.append(f"    let mut {body_var}: u32 = {body_start}_u32;\n")
            env[body_var] = body_start
        else:
            body_var = rng.choice(body_candidates)
            body_start = env[body_var]
        body_op, body_fn = rng.choice([("+", cadd), ("*", cmul)])
        body_const = rng.choice([1, 2, 3, 5])
        if direction == "down":
            cond = f"{var} > {limit}_u32"
            update = f"{var} = {var} - {step}_u32"
            # Body runs at v=start, start-step, ... while v > limit: the
            # count is an upper bound; a checked-sub trap stops the walk.
            bound = max(0, (start - limit + step - 1) // step) if start > limit else 0
        else:
            cond = f"{var} < {limit}_u32"
            update = f"{var} = {var} + {step}_u32"
            bound = max(0, (limit - start + step - 1) // step) if start < limit else 0
        lines.append(f"    while ({cond}) {{\n")
        lines.append(f"        {body_var} = {body_var} {body_op} {body_const}_u32;\n")
        lines.append(f"        {update};\n")
        lines.append("    }\n")
        value = body_start
        counter = start
        for _ in range(bound):
            value = body_fn(value, body_const)
            if body_var == var:
                # Both updates land on one cell: the body runs first, then
                # the walker step, exactly the statement order the loop
                # emits, and checked traps fire identically on the path.
                value = csub(value, step) if direction == "down" else cadd(value, step)
            else:
                counter = csub(counter, step) if direction == "down" else cadd(counter, step)
        env[body_var] = value
        if body_var != var:
            env[var] = counter
        budget[0] -= 3
    elif choice < 0.92:
        # for over a constant bound, accumulating into one live value
        bound = rng.randrange(0, 12)
        acc = rng.choice(sorted(env))
        acc_start = env[acc]
        step = rng.choice([1, 2, 3])
        inclusive = rng.random() < 0.5
        span = range(0, bound + (1 if inclusive else 0))
        op = "..=" if inclusive else ".."
        lines.append(f"    for i in 0_u32{op}{bound}_u32 {{\n")
        lines.append(f"        {acc} = {acc} + {step}_u32;\n")
        lines.append("    }\n")
        value = acc_start
        for _ in span:
            value = cadd(value, step)
        env[acc] = value
        budget[0] -= 2
    elif choice < 0.945:
        # 0.2.1 reference surface: borrow a live value and read through
        # the dereference (shared) or write through it (exclusive). The
        # mirror is the plain env update — borrows never trap.
        var = rng.choice(sorted(env))
        # Unique binding names per statement: shadowing is illegal in
        # this language, so a second borrow statement in one body must
        # not reuse `r`. The borrow lives inside its own block so the
        # loan releases at the block's discharge (the checker's scope
        # rule), keeping later borrow statements of the same variable
        # legal exactly as the walker models it.
        shared_name, mut_name = f"br{budget[0]}", f"mr{budget[0]}"
        if rng.random() < 0.5:
            lines.append("    {\n")
            lines.append(f"        let {shared_name}: &u32 = &{var};\n")
            lines.append(f"        print_line(*{shared_name});\n")
            lines.append("    }\n")
            out.append(f"{env[var]}\n")
        else:
            written = rng.randrange(0, 1 << 16)
            lines.append("    {\n")
            lines.append(f"        let {mut_name}: &mut u32 = &mut {var};\n")
            lines.append(f"        *{mut_name} = {written}_u32;\n")
            lines.append(f"        print_line(*{mut_name});\n")
            lines.append("    }\n")
            env[var] = written
            out.append(f"{written}\n")
        budget[0] -= 2
    elif choice < 0.975:
        # 0.2 multi-payload enum: construct Pair, match with both
        # payloads bound, add through the checked operator (the mirror
        # raises on the same overflow the binary would trap on), and
        # print the arm value.
        lhs, lval = _operand(rng, env)
        rhs, rval = _operand(rng, env)
        fallback = rng.randrange(0, 1 << 16)
        # Arm bindings carry a per-statement counter: a second enum
        # statement in the same body would otherwise shadow the first
        # match's names, and the enum binding itself needs its terminal
        # drop at the statement end.
        tag = budget[0]
        pair_x, pair_y = f"x{tag}", f"y{tag}"
        enum_val, match_val = f"p{tag}", f"m{tag}"
        lines.append(f"    let {enum_val}: P = P::Pair({lhs}, {rhs});\n")
        lines.append(f"    let {match_val}: u32 = match {enum_val} {{\n")
        lines.append(f"        P::Pair({pair_x}, {pair_y}) => {{ {pair_x} + {pair_y} }}\n")
        lines.append(f"        P::Empty => {{ {fallback}_u32 }}\n")
        lines.append("    };\n")
        lines.append(f"    drop({enum_val});\n")
        lines.append(f"    print_line({match_val});\n")
        out.append(f"{cadd(lval, rval)}\n")
        budget[0] -= 3
    else:
        # 0.2 value-base indexing + variant-let: the aggregate call
        # result indexes directly, and a payload-less variant let feeds
        # the same match table.
        lhs, lval = _operand(rng, env)
        rhs, rval = _operand(rng, env)
        fallback = rng.randrange(0, 1 << 16)
        if rng.random() < 0.5:
            tuple_val = f"t{budget[0]}"
            lines.append(f"    let {tuple_val}: (u32, u32) = make({lhs}, {rhs});\n")
            lines.append(f"    print_line({tuple_val}[0_u32] + make({lhs}, {rhs})[1_u32]);\n")
            out.append(f"{cadd(lval, rval)}\n")
            budget[0] -= 2
        else:
            tag = budget[0]
            empty_x = f"x{tag}"
            enum_val, match_val = f"e{tag}", f"m{tag}"
            lines.append(f"    let {enum_val}: P = P::Empty;\n")
            lines.append(f"    let {match_val}: u32 = match {enum_val} {{\n")
            lines.append(f"        P::Pair({empty_x}, y{tag}) => {{ {empty_x} }}\n")
            lines.append(f"        P::Empty => {{ {fallback}_u32 }}\n")
            lines.append("    };\n")
            lines.append(f"    drop({enum_val});\n")
            lines.append(f"    print_line({match_val});\n")
            out.append(f"{fallback}\n")
            budget[0] -= 2


# 0.2.1 surface exercised by the fuzzer: a multi-payload enum and an
# aggregate-returning function (value-base indexing targets).
FUZZ_DECLS = (
    "enum P { Pair(u32, u32), Empty }\n"
    "fn make(x: u32, y: u32) -> (u32, u32) effects { panic } {\n"
    "    return (x, y);\n"
    "}\n"
)


def gen_valid(seed: int) -> tuple:
    """Like gen_valid but reports the panic expectation when a trap fires."""
    rng = random.Random(0xBEEF0000 + seed)
    env: dict = {}
    out: list = []
    budget = [rng.randrange(6, 22)]
    lines = ["    let mut v1: u32 = 0_u32;\n"]
    env["v1"] = 0
    panic_code = 0
    try:
        while budget[0] > 0:
            _stmts(rng, env, out, budget, lines)
    except TPanic as panic:
        panic_code = panic.code
    lines.append("    return 0_u32;\n")
    source = (PRELUDE + FUZZ_DECLS
              + "fn main() -> u32 effects { panic } {\n" + "".join(lines) + "}\n")
    if panic_code:
        return source, {"stdout": "".join(out), "exit": 100 + panic_code,
                        "stderr": f"panic {panic_code}\n"}
    return source, {"stdout": "".join(out), "exit": 0, "stderr": ""}


def gen_mutation(source: str, seed: int) -> str:
    """Corrupts a valid source into a robustness row."""
    rng = random.Random(0xDEAD0000 + seed)
    text = source
    mode = rng.randrange(5)
    if mode == 0:  # truncate at a random byte
        cut = rng.randrange(1, max(2, len(text)))
        text = text[:cut]
    elif mode == 1:  # delete a random line
        lines = text.splitlines(keepends=True)
        if len(lines) > 2:
            del lines[rng.randrange(1, len(lines) - 1)]
            text = "".join(lines)
    elif mode == 2:  # inject garbage bytes
        at = rng.randrange(0, max(1, len(text)))
        junk = "".join(rng.choice("@#$%^&*()<>[]{}`~\x01\xff") for _ in range(rng.randrange(1, 8)))
        text = text[:at] + junk + text[at:]
    elif mode == 3:  # duplicate a random line
        lines = text.splitlines(keepends=True)
        if len(lines) > 2:
            pick = rng.randrange(1, len(lines) - 1)
            lines.insert(pick, lines[pick])
            text = "".join(lines)
    else:  # swap two random lines
        lines = text.splitlines(keepends=True)
        if len(lines) > 4:
            a = rng.randrange(1, len(lines) - 1)
            b = rng.randrange(1, len(lines) - 1)
            lines[a], lines[b] = lines[b], lines[a]
            text = "".join(lines)
    return text
