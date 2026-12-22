#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSelectionClassEntry = std::uint8_t (__cdecl*)(
    const void* class_record) noexcept;
using ActionSelectionRecordByteEntry = std::uint8_t (__cdecl*)(
    const void* record) noexcept;
using ActionSelectionIdentityEntry = std::uint32_t (__cdecl*)(
    const void* unit_record) noexcept;
using ActionSelectionPredicateEntry = std::uint32_t (__cdecl*)(
    const void* unit_record) noexcept;
using ActionSelectionScoreEntry = std::uint8_t (__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;

struct ActionSelectionWeightDependencies {
  ActionSelectionRecordByteEntry record_byte;
  ActionSelectionIdentityEntry unit_identity;
  ActionSelectionClassEntry class_byte_action_condition_weight_dependencies;
  ActionSelectionPredicateEntry unit_predicate;
  ActionSelectionScoreEntry score_action_selection_weight_dependencies;
};

ActionSelectionWeightDependencies&
action_selection_weight_dependencies() noexcept;
void reset_action_selection_weight_dependencies() noexcept;

// Native function 0x004213A3. Read acting and selected record bytes, classify
// the acting action through 0x00425AB0, and require 0x0043FF54 on the selected
// unit record. Only class zero with a nonzero dword slot at object+0x84 uses a
// weight: selected greater than acting yields three, otherwise four. All other
// surviving paths retain weight zero. Recompute the selected unit identity and
// selected action record before scoring, then multiply the score low byte and
// divide unsigned by ten.
std::uint32_t __fastcall action_selection_weight(
    const std::uint8_t* object, void* unused_edx,
    std::uint32_t slot_index) noexcept;

}  // namespace caocao::native
