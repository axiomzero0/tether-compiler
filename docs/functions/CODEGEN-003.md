# CODEGEN-003

Lowers TIR types onto LLVM types: scalars by width, references and pointers onto ptr, aggregates onto declared struct layouts, arrays and byte arrays.

Source: `include/tether/codegen/llvm_emit_internal.hpp`.

## Tier 1: Beginner

Lowers TIR types onto LLVM types: scalars by width, references and pointers onto ptr, aggregates onto declared struct layouts, arrays and byte arrays.

Layout must match the frontend LP64 model: char is 4 bytes (i32), enums 4 bytes (i32), isize/usize and all references 8 bytes (i64 / ptr); declared structs use llvm::StructType::create with the packed flag only when TirStruct::repr says packed.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/codegen/llvm_emit_internal.hpp`. On failure it does the following,
without any silent fallback: returns null for types that cannot be materialized in value position (unknown struct without a size, error kinds); callers emit lower_unsupported_construct.

**Preconditions.** module struct entries carry complete field types, size, and alignment.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields) per struct, memoized per name id.

**Failure paths.** returns null for types that cannot be materialized in value position (unknown struct without a size, error kinds); callers emit lower_unsupported_construct.

**Evidence.** codegen_test struct natural and packed layout cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns null for types that cannot be materialized in value position (unknown struct without a size, error kinds); callers emit lower_unsupported_construct. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   module struct entries carry complete field types, size, and alignment.

