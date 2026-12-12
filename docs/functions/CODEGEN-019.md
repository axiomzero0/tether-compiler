# CODEGEN-019

Lowers one TIR type onto its LLVM value type: scalars by width, references onto ptr, aggregates onto declared layouts or byte arrays.

Source: `cold/codegen/llvm_emit_module.cpp`.

## Tier 1: Beginner

Lowers one TIR type onto its LLVM value type: scalars by width, references onto ptr, aggregates onto declared layouts or byte arrays.

The frontend LP64 model fixes widths; aggregates materialize through the declared struct layouts or byte-sized arrays.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: returns nullptr for kinds that never reach value position in 0.1; callers emit lower_unsupported_construct.

**Preconditions.** array types carry a non-null element and nonzero length; sized struct records carry size_bytes.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per scalar, O(fields) per declared struct, memoized per name id.

**Failure paths.** returns nullptr for kinds that never reach value position in 0.1; callers emit lower_unsupported_construct.

**Evidence.** codegen_test scalar, reference, array, and struct cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns nullptr for kinds that never reach value position in 0.1; callers emit lower_unsupported_construct. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   array types carry a non-null element and nonzero length; sized struct records carry size_bytes.

