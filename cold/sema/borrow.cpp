// CEP:FILE: cold/sema/borrow.cpp
// CEP:WHAT: TOBA state construction: place interning, loan tables, snapshot machinery, declaration records, and the shape vocabulary (TTH-004 sections 2, 8, 14).
// CEP:WHY: Affine ownership and field-sensitive borrowing need one canonical abstract state; the walk unit applies its effects.
// CEP:CLASS: CEP-1
// CEP:STATUS: complete
// CEP:FAILURE: reports driver_capacity_exceeded through the sink beyond the place or loan budgets.
// CEP:ASSUMES: the CheckedProgram comes from a successful TypeChecker::check; the parser seeded the sema/names.hpp vocabulary.
// CEP:COST: O(declarations + interned places); dedup scans are linear in the bounded tables.
// CEP:EVIDENCE: unit tests tests/unit/sema/borrow_test.cpp (OWN-TEST-001..036 subset).

#include "tether/sema/borrow.hpp"

#include "tether/sema/borrow_internal.hpp"

#include "tether/sema/names.hpp"

#include <cassert>
#include <vector>

namespace tether::sema {

namespace borrow_detail {

[[nodiscard]] auto is_init_like(std::uint8_t state) noexcept -> bool {
    return state == kStInit || state == kStMaybeUninit || state == kStMaybeMoved
        || state == kStMaybeDestroyed;
}

[[nodiscard]] auto unary_is_move(const ast::Expr& expr) noexcept -> bool {
    return expr.kind == ast::NodeKind::expr_unary
        && expr.unary_op == static_cast<std::uint8_t>(ast::UnaryOp::move_);
}

// CEP:WHAT: Joins two abstract ownership states at a control-flow merge.
// CEP:WHY: Affine states must intersect on every path; disagreement yields the more restrictive summary (TTH-004 section 11.2).
// CEP:STATUS: complete
// CEP:FAILURE: none; pure function of the two inputs.
// CEP:ASSUMES: inputs are valid OwnerState values.
// CEP:COST: O(1).
// CEP:EVIDENCE: branch-merge cases of tests/unit/sema/borrow_test.cpp.
auto join_state(std::uint8_t a, std::uint8_t b) noexcept -> std::uint8_t {
    if (a == b) {
        return a;
    }
    const std::uint8_t lo = a < b ? a : b;
    const std::uint8_t hi = a < b ? b : a;
    if (lo == kStUninit && hi == kStInit) {
        return kStMaybeUninit;
    }
    if (lo == kStInit && (hi == kStMoved || hi == kStGone)) {
        return kStMaybeMoved;
    }
    if (lo == kStInit && hi == kStDestroyed) {
        return kStMaybeDestroyed;
    }
    if (lo >= kStMoved && lo <= kStGone && hi >= kStMoved && hi <= kStGone) {
        return kStGone;
    }
    /*
     * (Uninit, Moved) and (Uninit, Destroyed): the second side's value was
     * consumed on its path and never existed on the Uninit path, so no path
     * still owns a value: Gone keeps the read rejected (use_after_move, the
     * accurate class for a consumed value) and, like the previous
     * MaybeUninit label, carries no destruction obligation. Reads and
     * obligations are unchanged; only the diagnostic class of the read
     * changes.
     */
    if (lo == kStUninit && (hi == kStMoved || hi == kStDestroyed)) {
        return kStGone;
    }
    /*
     * Remaining pairs keep the MaybeMoved default. The default is what
     * keeps the open ownership obligations of nested conditional
     * initialization and conditional destruction enforceable
     * (discharge_scope checks MaybeMoved), so relabeling a pair such as
     * (Uninit, MaybeDestroyed) to its family Maybe state would silently
     * drop the obligation; the obligation-carrying lattice redesign is
     * recorded as an open 0.3 checker obligation in the round record.
     */
    return kStMaybeMoved;
}

// CEP:WHAT: Joins two loan activation values for a control-flow merge.
// CEP:WHY: Loans must block on every path where they exist; a loan ended on one live path while still active or maybe-active on the other exists-with-uncertain-termination on the join and must stay blocking (kLnMaybe); only a loan ended on one path and never created or ended on the other is dead at the join (kLnEnded).
// CEP:STATUS: complete
// CEP:FAILURE: none.
// CEP:ASSUMES: inputs are valid LoanActive values.
// CEP:COST: O(1).
// CEP:EVIDENCE: the conditional end_borrow rejection case of the borrow unit suite (a one-sided end_borrow followed by a borrow of the target must report borrow_conflict).
auto join_loan(std::uint8_t a, std::uint8_t b) noexcept -> std::uint8_t {
    if (a == b) {
        return a;
    }
    if ((a == kLnEnded && b == kLnInactive) || (b == kLnEnded && a == kLnInactive)) {
        return kLnEnded;
    }
    /*
     * Ended joined with Active or Maybe stays Maybe: the never-ended paths
     // still hold the loan, and kLnEnded does not block. Returning Ended here
     // (the previous rule) unblocked conditionally terminated exclusive
     // loans and accepted real conflicts (round-12 finding).
     */
    return kLnMaybe;
}

// CEP:WHAT: Reports whether two place paths denote overlapping storage.
// CEP:WHY: Distinct fields and unequal constant indices are disjoint; prefixes, dynamic indices, and mixed projections conservatively overlap (TTH-004 section 8).
// CEP:STATUS: complete
// CEP:FAILURE: none.
// CEP:ASSUMES: both places belong to the same function state.
// CEP:COST: O(steps).
// CEP:EVIDENCE: disjoint-field and array-index cases of tests/unit/sema/borrow_test.cpp.
auto places_overlap(const Place& a, const Place& b) noexcept -> bool {
    if (a.root != b.root) {
        return false;
    }
    const std::uint32_t common = a.step_count < b.step_count ? a.step_count : b.step_count;
    for (std::uint32_t index = 0; index < common; index += 1U) {
        const PlaceStep& sa = a.steps[index];
        const PlaceStep& sb = b.steps[index];
        if (sa.is_index != sb.is_index) {
            return true;
        }
        if (sa.is_index) {
            if (sa.dynamic || sb.dynamic) {
                return true;
            }
            if (sa.index_value != sb.index_value) {
                return false;
            }
            continue;
        }
        if (sa.name_id != sb.name_id) {
            return false;
        }
    }
    return true;
}

[[nodiscard]] auto place_is_prefix(const Place& parent, const Place& child) noexcept -> bool {
    if (parent.root != child.root || parent.step_count > child.step_count) {
        return false;
    }
    for (std::uint32_t index = 0; index < parent.step_count; index += 1U) {
        const PlaceStep& sp = parent.steps[index];
        const PlaceStep& sc = child.steps[index];
        if (sp.is_index != sc.is_index) {
            return false;
        }
        if (sp.is_index) {
            if (sp.dynamic != sc.dynamic || sp.index_value != sc.index_value) {
                return false;
            }
        } else if (sp.name_id != sc.name_id) {
            return false;
        }
    }
    return true;
}

// CEP:WHAT: Captures and restores the mutable abstract state around branch walks.
// CEP:WHY: Branches walk from the same entry state; snapshots make the merge deterministic (TTH-004 section 11.2); the identity-table sizes captured with the state make every restore index-consistent, so replayed or restored-away bindings cannot desynchronize later slot ids from the state arrays (observed as false use_uninitialized on parameters of a function following a loop-bearing function).
// CEP:STATUS: complete
// CEP:FAILURE: none; vectors are bounded by the place, slot, and loan budgets.
// CEP:ASSUMES: called between complete effects only.
// CEP:COST: O(state size).
// CEP:EVIDENCE: branch and loop cases of tests/unit/sema/borrow_test.cpp; the identity-size capture is regression-tested by the loop-then-function replay case and the asymmetric branch-binding case.
auto take_snapshot(BorrowState& state) noexcept -> Snapshot {
    Snapshot snap{};
    snap.places = state.pstate;
    snap.slots = state.sstate;
    snap.loans = state.lstate;
    snap.loan_records = state.loans;
    snap.diverged = state.diverged;
    snap.exited_via_break = state.exited_via_break;
    snap.slot_count = state.slots.size();
    snap.place_count = state.places.size();
    assert(snap.slots.size() == snap.slot_count);
    assert(snap.places.size() == snap.place_count);
    assert(snap.loans.size() == snap.loan_records.size());
    return snap;
}

auto restore_snapshot(BorrowState& state, const Snapshot& snap) noexcept -> void {
    state.pstate = snap.places;
    state.sstate = snap.slots;
    state.lstate = snap.loans;
    state.loans = snap.loan_records;
    state.diverged = snap.diverged;
    state.exited_via_break = snap.exited_via_break;
    // The slot and place identity tables shrink back to the captured sizes
    // together with the state arrays: bindings walked inside a restored-away
    // branch or loop replay pass have no state entries after the array
    // restore, so keeping their identity records desynchronizes every later
    // slot id from the state index (bind_slot returns slots.size()-1 while
    // sstate carries only the restored prefix). The bound is exact: the
    // snapshot recorded the identity sizes at capture.
    state.slots.resize(snap.slot_count);
    state.places.resize(snap.place_count);
    assert(state.slots.size() == state.sstate.size());
    assert(state.places.size() == state.pstate.size());
    assert(state.loans.size() == state.lstate.size());
    // Loans restore by record, not by truncation: an unterminated loan
    // created inside a restored-away branch outlives that branch's scope and
    // must survive the restore with its identity (target place, exclusivity)
    // intact so the flow join can still report it blocking; its target place
    // id is below the snapshot's place count by construction.
    for (std::size_t index = 0; index < state.loans.size(); index += 1U) {
        assert(state.loans[index].target == kNoPlace
               || state.loans[index].target < state.places.size());
    }
}

// CEP:WHAT: Merges two branch snapshots into the live state: places and slots bounded by the shared entry prefix with identity-table truncation to the same bound, loans as the sound union of both sides' beyond-entry records.
// CEP:WHY: Ownership states intersect at joins; only bindings alive at the branch entry survive the join because branch-local bindings discharged at their own scope exit, and joining their indices across different branch bindings would intersect unrelated slots (TTH-004 section 11.2); the identity tables must shrink with the state arrays or every later bind_slot indexes past the state arrays (observed as out-of-allocation writes under ASAN on the branch-asymmetry regression case); loans are the exception on both counts: a loan created and never terminated inside a live branch outlives that branch's scope and must survive the join with its identity intact, and index-joining two arms' differently-targeted loans drops one arm's loan entirely (a false accept), so each arm's beyond-entry records are appended with their own states — except loans whose target place is itself branch-local (the owner is unnameable after the join, so the loan can never block a later operation and is dropped rather than dereferenced stale).
// CEP:STATUS: complete
// CEP:FAILURE: none.
// CEP:ASSUMES: both snapshots came from the same entry point, which bounds the place and slot joins and names the loan prefix shared by both sides (arms walk from the restored entry, so both sides' below-entry loan records are identical); a diverged branch never reaches this merge (its exit is adopted whole by the caller); the caller's live identity sizes are irrelevant because the merge truncates them to the entry bound itself.
// CEP:COST: O(entry state size + both sides' loan counts).
// CEP:EVIDENCE: definite-initialization merge cases of tests/unit/sema/borrow_test.cpp, the asymmetric branch-binding counts case (no cross-binding index joins, no identity desync), the unterminated-branch-loan case (one-sided loan merges to Maybe and still blocks), the two-arms-different-targets case (both loans survive and both later borrows reject), and the arm-local-owner case (the dead loan is dropped and a later fresh borrow accepts).
auto merge_snapshots(BorrowState& state, const Snapshot& entry, const Snapshot& left,
                     const Snapshot& right) noexcept -> void {
    const std::size_t place_count = entry.places.size();
    state.pstate.resize(place_count);
    for (std::size_t index = 0; index < place_count; index += 1U) {
        state.pstate[index] = join_state(left.places[index], right.places[index]);
    }
    const std::size_t slot_count = entry.slots.size();
    state.sstate.resize(slot_count);
    for (std::size_t index = 0; index < slot_count; index += 1U) {
        state.sstate[index] = join_state(left.slots[index], right.slots[index]);
    }
    /*
     * The identity tables shrink with the state arrays to the entry bound:
     * the merge overwrites every state element it reads, but the live
     * tables may sit at either arm's exit size (walk_if merges from the
     * else-exit state), so truncation here — not a caller-side restore — is
     * what keeps bind_slot's returned ids inside the state arrays.
     */
    state.slots.resize(slot_count);
    state.places.resize(place_count);
    /*
     * Loans join in two disjoint ranges. Below the entry loan count both
     * sides hold identical records (each arm walked from the restored entry)
     * and the states lattice-join by index. Above it, each arm's created
     * loans are appended with their own side's state — a one-sided Active
     * loan becomes Maybe (blocking on the paths that reach the join) and an
     * Ended loan stays Ended — so two arms opening loans on different
     * targets both survive with their own records instead of one being
     * silently dropped. Loans whose target place id is at or above the
     * entry place count were opened on branch-local bindings: the owner is
     // dead at the join, no later operation can name that place, and the
     // record is dropped rather than left pointing at a stale place id.
     */
    const std::size_t entry_loans = entry.loans.size();
    const std::size_t entry_places = entry.places.size();
    std::vector<Loan> merged_loans{};
    std::vector<std::uint8_t> merged_lstate{};
    merged_loans.reserve(left.loans.size() + right.loans.size());
    merged_lstate.reserve(left.loans.size() + right.loans.size());
    for (std::size_t index = 0; index < entry_loans; index += 1U) {
        merged_loans.push_back(left.loan_records[index]);
        merged_lstate.push_back(join_loan(left.loans[index], right.loans[index]));
    }
    const auto append_side = [&](const Snapshot& side) {
        for (std::size_t index = entry_loans; index < side.loans.size(); index += 1U) {
            if (index >= side.loan_records.size()
                || (side.loan_records[index].target != kNoPlace
                    && side.loan_records[index].target >= entry_places)) {
                continue;
            }
            const std::uint8_t side_state = side.loans[index];
            merged_loans.push_back(side.loan_records[index]);
            merged_lstate.push_back(side_state == kLnActive ? kLnMaybe : side_state);
        }
    };
    append_side(left);
    append_side(right);
    state.loans = merged_loans;
    state.lstate = merged_lstate;
    assert(state.slots.size() == state.sstate.size());
    assert(state.places.size() == state.pstate.size());
    assert(state.loans.size() == state.lstate.size());
    for (std::size_t index = 0; index < state.loans.size(); index += 1U) {
        assert(state.loans[index].target == kNoPlace
               || state.loans[index].target < state.places.size());
    }
    state.diverged = left.diverged && right.diverged;
    state.exited_via_break = left.exited_via_break && right.exited_via_break;
}

// CEP:WHAT: Reports whether any active loan overlaps the given place.
// CEP:WHY: While a loan is active the owner place is suspended entirely, even for reads (TTH-004 section 4.1).
// CEP:STATUS: complete
// CEP:FAILURE: none.
// CEP:ASSUMES: loan table is current for the walking path.
// CEP:COST: O(loans).
// CEP:EVIDENCE: owner-suspension cases of tests/unit/sema/borrow_test.cpp.
auto loan_blocks(BorrowState& state, std::uint32_t place) noexcept -> bool {
    if (place == kNoPlace) {
        return false;
    }
    for (std::size_t index = 0; index < state.loans.size(); index += 1U) {
        const std::uint8_t active = state.lstate[index];
        if (active != kLnActive && active != kLnMaybe) {
            continue;
        }
        if (places_overlap(state.places[state.loans[index].target], state.places[place])) {
            return true;
        }
    }
    return false;
}

// CEP:WHAT: Finds the active loan that conflicts with creating a new loan on a place.
// CEP:WHY: Exclusive loans exclude every overlapping loan; shared loans exclude overlapping exclusive loans (TTH-004 sections 4.2, 8.2).
// CEP:STATUS: complete
// CEP:FAILURE: returns -1 when creation is legal.
// CEP:ASSUMES: reborrow children skip this scan because the parent loan already authorizes the place.
// CEP:COST: O(loans).
// CEP:EVIDENCE: overlapping-borrow rejection cases of tests/unit/sema/borrow_test.cpp.
auto conflicting_loan(BorrowState& state, std::uint32_t place, bool exclusive) noexcept -> std::int32_t {
    if (place == kNoPlace) {
        return -1;
    }
    for (std::size_t index = 0; index < state.loans.size(); index += 1U) {
        const std::uint8_t active = state.lstate[index];
        if (active != kLnActive && active != kLnMaybe) {
            continue;
        }
        const Loan& loan = state.loans[index];
        if (!places_overlap(state.places[loan.target], state.places[place])) {
            continue;
        }
        if (exclusive || loan.exclusive) {
            return static_cast<std::int32_t>(index);
        }
    }
    return -1;
}

// CEP:WHAT: Counts active child loans derived from the given parent loan.
// CEP:WHY: A parent reference cannot be used while a child reborrow is active (TTH-004 section 6.4).
// CEP:STATUS: complete
// CEP:FAILURE: none.
// CEP:ASSUMES: child loans record their parent id at creation.
// CEP:COST: O(loans).
// CEP:EVIDENCE: parent-use-during-child case of tests/unit/sema/borrow_test.cpp.
auto active_child_count(BorrowState& state, std::int32_t loan_id) noexcept -> std::uint32_t {
    std::uint32_t count = 0;
    for (std::size_t index = 0; index < state.loans.size(); index += 1U) {
        const std::uint8_t active = state.lstate[index];
        if ((active == kLnActive || active == kLnMaybe) && state.loans[index].parent == loan_id) {
            count += 1U;
        }
    }
    return count;
}

// CEP:WHAT: Finds another live handle slot bound to the same loan.
// CEP:WHY: end_borrow must not terminate a loan that other handles still reference.
// CEP:STATUS: complete
// CEP:FAILURE: returns kNoSlot when the caller is the only live handle.
// CEP:ASSUMES: handle liveness is the slot's init state.
// CEP:COST: O(slots).
// CEP:EVIDENCE: end_borrow-with-live-sibling case of tests/unit/sema/borrow_test.cpp.
auto other_live_handle(BorrowState& state, std::int32_t loan_id, std::uint32_t except_slot) noexcept -> std::uint32_t {
    for (std::size_t index = 0; index < state.slots.size(); index += 1U) {
        const Slot& slot = state.slots[index];
        if (slot.is_handle && slot.loan == loan_id && index != except_slot
            && state.sstate[index] == kStInit) {
            return static_cast<std::uint32_t>(index);
        }
    }
    return kNoSlot;
}

// CEP:WHAT: Interns a place for a binding root and projection steps, deduplicating structurally.
// CEP:WHY: Field-sensitive tracking needs one canonical record per accessed path; new sub-places inherit their parent state (TTH-004 section 9.2).
// CEP:STATUS: complete
// CEP:FAILURE: reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget.
// CEP:ASSUMES: deeper projections than kMaxPlaceSteps reuse the truncated prefix conservatively.
// CEP:COST: O(interned places) per lookup.
// CEP:EVIDENCE: field-sensitivity cases of tests/unit/sema/borrow_test.cpp.
// CEP:ID: BORROW-100
auto intern_place(BorrowState& state, std::uint32_t root, const PlaceStep* steps,
                  std::uint32_t step_count) noexcept -> std::uint32_t {
    if (step_count > kMaxPlaceSteps) {
        step_count = kMaxPlaceSteps;
    }
    for (std::size_t index = 0; index < state.places.size(); index += 1U) {
        const Place& existing = state.places[index];
        if (existing.root != root || existing.step_count != step_count) {
            continue;
        }
        bool equal = true;
        for (std::uint32_t step = 0; step < step_count && equal; step += 1U) {
            const PlaceStep& a = existing.steps[step];
            const PlaceStep& b = steps[step];
            equal = a.is_index == b.is_index && a.dynamic == b.dynamic
                && a.name_id == b.name_id && a.index_value == b.index_value;
        }
        if (equal) {
            return static_cast<std::uint32_t>(index);
        }
    }
    if (state.places.size() >= state.place_budget) {
        if (!state.capacity_reported) {
            emit_borrow_diag(state, core::DiagId::driver_capacity_exceeded, core::SourceRange{});
            state.capacity_reported = true;
        }
        return kNoPlace;
    }
    Place candidate{};
    candidate.root = root;
    candidate.step_count = step_count;
    for (std::uint32_t index = 0; index < step_count; index += 1U) {
        candidate.steps[index] = steps[index];
    }
    state.places.push_back(candidate);
    std::uint8_t inherited = kStUninit;
    if (step_count != 0U) {
        const std::uint32_t parent = intern_place(state, root, steps, step_count - 1U);
        if (parent != kNoPlace) {
            inherited = state.pstate[parent];
        }
    }
    state.pstate.push_back(inherited);
    return static_cast<std::uint32_t>(state.places.size() - 1U);
}

// CEP:WHAT: Walks module items into struct, enum, alias, and Drop-impl records.
// CEP:WHY: Copyability, field sensitivity, and the partial-move restriction need declaration facts the CheckedProgram does not pre-digest.
// CEP:STATUS: complete
// CEP:FAILURE: none; unrecognized items are ignored.
// CEP:ASSUMES: items are arena-allocated declaration nodes; mod_decl nesting is walked recursively.
// CEP:COST: O(declarations).
// CEP:EVIDENCE: copy-attribute and Drop-impl cases of tests/unit/sema/borrow_test.cpp.
// CEP:ID: BORROW-101
auto collect_declarations(BorrowState& state, const ast::Module& module) noexcept -> void {
    for (std::uint32_t index = 0; index < module.item_count; index += 1U) {
        const ast::Node* item = module.items != nullptr ? module.items[index] : nullptr;
        if (item == nullptr) {
            continue;
        }
        if (item->kind == ast::NodeKind::struct_decl) {
            const auto& decl = static_cast<const ast::StructDecl&>(*item);
            StructEntry entry{};
            entry.name_id = decl.name_id;
            for (std::uint32_t attr = 0; attr < decl.attributes.count; attr += 1U) {
                const ast::Attribute* attribute = decl.attributes.items != nullptr ? decl.attributes.items[attr] : nullptr;
                if (attribute != nullptr && attribute->name_id == builtin::kAttrCopy) {
                    entry.is_copy = true;
                }
            }
            for (std::uint32_t field = 0; field < decl.field_count; field += 1U) {
                const ast::Field* field_node = decl.fields != nullptr ? decl.fields[field] : nullptr;
                if (field_node == nullptr) {
                    continue;
                }
                entry.field_names.push_back(field_node->name_id);
                entry.field_types.push_back(field_node->type);
            }
            state.structs.push_back(entry);
        } else if (item->kind == ast::NodeKind::enum_decl) {
            const auto& decl = static_cast<const ast::EnumDecl&>(*item);
            EnumEntry entry{};
            entry.name_id = decl.name_id;
            for (std::uint32_t attr = 0; attr < decl.attributes.count; attr += 1U) {
                const ast::Attribute* attribute = decl.attributes.items != nullptr ? decl.attributes.items[attr] : nullptr;
                if (attribute != nullptr && attribute->name_id == builtin::kAttrCopy) {
                    entry.is_copy = true;
                }
            }
            state.enums.push_back(entry);
        } else if (item->kind == ast::NodeKind::type_alias) {
            const auto& decl = static_cast<const ast::TypeAliasDecl&>(*item);
            AliasEntry entry{};
            entry.name_id = decl.name_id;
            entry.target = decl.target;
            state.aliases.push_back(entry);
        } else if (item->kind == ast::NodeKind::impl_decl) {
            const auto& decl = static_cast<const ast::ImplDecl&>(*item);
            if (decl.has_trait && decl.trait_name_id == builtin::kTraitDrop && decl.target_type != nullptr) {
                for (StructEntry& entry : state.structs) {
                    if (entry.name_id == decl.target_type->name_id) {
                        entry.has_drop = true;
                    }
                }
            }
        } else if (item->kind == ast::NodeKind::mod_decl) {
            const auto& decl = static_cast<const ast::ModDecl&>(*item);
            ast::Module nested{};
            nested.items = decl.items;
            nested.item_count = decl.item_count;
            collect_declarations(state, nested);
        }
    }
}

// CEP:WHAT: Finds declaration records by nominal name.
// CEP:STATUS: complete
// CEP:FAILURE: none; returns null for unknown names.
// CEP:ASSUMES: none.
// CEP:COST: O(table size).
// CEP:EVIDENCE: aggregate-shape cases.
auto find_struct(BorrowState& state, std::uint32_t name_id) noexcept -> StructEntry* {
    for (StructEntry& entry : state.structs) {
        if (entry.name_id == name_id) {
            return &entry;
        }
    }
    return nullptr;
}

[[nodiscard]] auto find_enum(BorrowState& state, std::uint32_t name_id) noexcept -> const EnumEntry* {
    for (const EnumEntry& entry : state.enums) {
        if (entry.name_id == name_id) {
            return &entry;
        }
    }
    return nullptr;
}

// CEP:WHAT: Builds the canonical shape of a type expression, resolving aliases with bounded depth and memoizing by source node.
// CEP:WHY: Copyability, obligation, and aggregate decisions need one deterministic shape vocabulary independent of the type checker's arena types.
// CEP:STATUS: complete
// CEP:FAILURE: unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades.
// CEP:ASSUMES: the parser seeded the compiler vocabulary so primitive spellings carry builtin::kType* ids.
// CEP:COST: O(type expression size), memoized per TypeExpr node.
// CEP:EVIDENCE: shape-driven accept and reject cases of tests/unit/sema/borrow_test.cpp.
// CEP:ID: BORROW-102
// CEP:WHAT: Builds the borrow shape of a checked sema type (method targets).
// CEP:WHY: Self receivers have no written TypeExpr, so the receiver slot must
// be classified from the impl target the type checker resolved (TTH-014 impls).
// CEP:STATUS: complete
// CEP:FAILURE: returns kNoShape for unknown kinds and depth overflow.
// CEP:ASSUMES: the type came from the checked model, so name ids resolve.
// CEP:COST: O(shape store) dedup plus O(type size).
// CEP:EVIDENCE: impl-method borrow cases.
// CEP:ID: BORROW-220
auto shape_of_sema_type(BorrowState& state, const sema::Type& type, std::uint32_t depth) noexcept -> std::int32_t {
    if (depth > kMaxShapeDepth) {
        return kNoShape;
    }
    for (std::size_t index = 0U; index < state.shape_store.size(); index += 1U) {
        if (state.shape_store[index].sema_source == &type) {
            return static_cast<std::int32_t>(index);
        }
    }
    Shape shape{};
    shape.sema_source = &type;
    switch (type.kind) {
    case sema::TypeKind::bool_:
    case sema::TypeKind::char_:
    case sema::TypeKind::i8:
    case sema::TypeKind::i16:
    case sema::TypeKind::i32:
    case sema::TypeKind::i64:
    case sema::TypeKind::isize:
    case sema::TypeKind::u8:
    case sema::TypeKind::u16:
    case sema::TypeKind::u32:
    case sema::TypeKind::u64:
    case sema::TypeKind::usize:
        shape.kind = kShInt;
        break;
    case sema::TypeKind::f32:
    case sema::TypeKind::f64:
        shape.kind = kShFloat;
        break;
    case sema::TypeKind::raw_ptr:
    case sema::TypeKind::fn_ptr:
        shape.kind = kShRawPtr;
        break;
    case sema::TypeKind::ref_shared:
    case sema::TypeKind::ref_mut:
        shape.kind = type.is_mut ? kShRefMut : kShRefShared;
        shape.ref_mut = type.is_mut;
        shape.elem = type.element != nullptr ? shape_of_sema_type(state, *type.element, depth + 1U) : kNoShape;
        break;
    case sema::TypeKind::struct_:
        shape.kind = kShStruct;
        shape.name_id = type.name_id;
        break;
    case sema::TypeKind::enum_:
        shape.kind = kShEnum;
        shape.name_id = type.name_id;
        break;
    case sema::TypeKind::union_:
        shape.kind = kShStruct;
        shape.name_id = type.name_id;
        break;
    default:
        shape.kind = kShError;
        break;
    }
    state.shape_store.push_back(shape);
    return static_cast<std::int32_t>(state.shape_store.size() - 1U);
}

auto shape_of_type(BorrowState& state, const ast::TypeExpr* type, std::uint32_t depth) noexcept -> std::int32_t {
    if (type == nullptr || depth > kMaxShapeDepth) {
        return kNoShape;
    }
    for (std::size_t index = 0; index < state.shape_store.size(); index += 1U) {
        if (state.shape_store[index].source == type) {
            return static_cast<std::int32_t>(index);
        }
    }
    Shape shape{};
    shape.source = type;
    switch (type->kind) {
    case ast::NodeKind::type_path: {
        shape.name_id = type->name_id;
        const TypeKind primitive = builtin::primitive_kind_for(type->name_id);
        if (primitive != TypeKind::error) {
            shape.kind = (primitive == TypeKind::f32 || primitive == TypeKind::f64) ? kShFloat : kShInt;
        } else if (type->name_id == builtin::kTypeRawPtr) {
            shape.kind = kShRawPtr;
        } else {
            bool resolved = false;
            for (const AliasEntry& alias : state.aliases) {
                if (alias.name_id == type->name_id) {
                    return shape_of_type(state, alias.target, depth + 1U);
                }
            }
            if (find_struct(state, type->name_id) != nullptr) {
                shape.kind = kShStruct;
                resolved = true;
            }
            if (!resolved && find_enum(state, type->name_id) != nullptr) {
                shape.kind = kShEnum;
                resolved = true;
            }
            if (!resolved) {
                shape.kind = kShError;
            }
        }
        break;
    }
    case ast::NodeKind::type_fn_ptr:
        // Function pointers are address-sized values, copy-like raw
        // pointers: binding them needs no terminal action.
        shape.kind = kShRawPtr;
        break;
    case ast::NodeKind::type_ref:
        shape.kind = type->is_mut ? kShRefMut : kShRefShared;
        shape.ref_mut = type->is_mut;
        shape.elem = shape_of_type(state, type->element, depth + 1U);
        break;
    case ast::NodeKind::type_ptr:
        shape.kind = kShRawPtr;
        break;
    case ast::NodeKind::type_array:
        shape.kind = kShArray;
        shape.length = type->const_value;
        shape.elem = shape_of_type(state, type->element, depth + 1U);
        break;
    case ast::NodeKind::type_slice:
        shape.kind = kShSlice;
        shape.elem = shape_of_type(state, type->element, depth + 1U);
        break;
    case ast::NodeKind::type_tuple:
        shape.kind = kShTuple;
        shape.elem = type->arg_count != 0U && type->args != nullptr
            ? shape_of_type(state, type->args[0], depth + 1U) : kNoShape;
        break;
    case ast::NodeKind::type_unit:
        shape.kind = kShUnit;
        break;
    case ast::NodeKind::type_never:
        shape.kind = kShNever;
        break;
    default:
        shape.kind = kShError;
        break;
    }
    state.shape_store.push_back(shape);
    return static_cast<std::int32_t>(state.shape_store.size() - 1U);
}

auto emit_borrow_diag(BorrowState& state, core::DiagId id, const core::SourceRange& range) noexcept -> void {
    core::Diagnostic diagnostic{};
    diagnostic.id = id;
    diagnostic.stage = core::Stage::borrow;
    diagnostic.range = range;
    state.sink->emit(diagnostic);
    state.errors += 1U;
}

auto shape_is_copy(const std::vector<Shape>& shapes, std::int32_t shape_index, std::uint32_t depth) noexcept -> bool {
    if (shape_index < 0 || shape_index >= static_cast<std::int32_t>(shapes.size()) || depth > kMaxShapeDepth) {
        return false;
    }
    const Shape& shape = shapes[static_cast<std::size_t>(shape_index)];
    switch (shape.kind) {
    case kShUnit:
    case kShNever:
    case kShBool:
    case kShChar:
    case kShInt:
    case kShFloat:
    case kShRawPtr:
    case kShFnPtr:
    case kShRefShared:
        return true;
    case kShArray:
    case kShTuple:
        return shape.elem == kNoShape || shape_is_copy(shapes, shape.elem, depth + 1U);
    default:
        return false;
    }
}

auto shape_name_id(const std::vector<Shape>& shapes, std::int32_t shape_index) noexcept -> std::uint32_t {
    if (shape_index < 0 || shape_index >= static_cast<std::int32_t>(shapes.size())) {
        return 0U;
    }
    return shapes[static_cast<std::size_t>(shape_index)].name_id;
}

auto struct_is_copy(BorrowState& state, std::uint32_t name_id) noexcept -> bool {
    const StructEntry* entry = find_struct(state, name_id);
    return entry != nullptr && entry->is_copy;
}

auto enum_is_copy(BorrowState& state, std::uint32_t name_id) noexcept -> bool {
    const EnumEntry* entry = find_enum(state, name_id);
    return entry != nullptr && entry->is_copy;
}

}

}
