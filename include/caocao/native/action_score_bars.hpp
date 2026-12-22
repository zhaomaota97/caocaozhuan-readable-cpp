#pragma once

#include <cstdint>

namespace caocao::native {

using ActionScoreBarUnitRecordEntry = const void*(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionScoreBarRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionScoreBarUnitEntryIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionScoreBarActionEntry = const void*(__cdecl*)(
    std::uint32_t entry_index) noexcept;
using ActionScoreBarRecordTripleEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionScoreBarConditionClassEntry = std::uint32_t(__cdecl*)(
    std::uint32_t entry_index) noexcept;
using ActionScoreBarScoreEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionScoreBarSaturatingSubtractEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using ActionScoreBarSpecialWordEntry = std::uint16_t(__fastcall*)(
    const void* special_record, void* unused_edx) noexcept;
using ActionScoreBarReceiverPredicateEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;

struct ActionScoreBarDependencies {
  ActionScoreBarUnitRecordEntry unit_record;
  ActionScoreBarRecordByteEntry record_byte_2c;
  ActionScoreBarUnitEntryIndexEntry unit_entry_index;
  ActionScoreBarActionEntry action_entry;
  ActionScoreBarRecordTripleEntry record_triple_2e;
  ActionScoreBarConditionClassEntry condition_class;
  ActionScoreBarScoreEntry score;
  ActionScoreBarSaturatingSubtractEntry saturating_subtract;
  ActionScoreBarSpecialWordEntry special_word;
  ActionScoreBarReceiverPredicateEntry receiver_predicate;
};

ActionScoreBarDependencies& action_score_bar_dependencies() noexcept;
void reset_action_score_bar_dependencies() noexcept;

// Native function 0x0040379B. Compute the first action-panel score bar from
// the selected unit's current field and record bytes, the projected slot score
// at receiver+0x84, the special-record word, and the floored action score at
// receiver+8. The final multiplication is unsigned before division by ten.
std::uint32_t __fastcall action_panel_score_bar_action_score_bars_slot_1(
    const void* receiver, void* unused_edx,
    std::uint32_t unit_index) noexcept;

// Native function 0x0040397D. Compute the condition-gated second action-panel
// score bar. A nonzero condition class suppresses the score; otherwise the
// native 1/2/3 branch value is applied to the floored receiver score.
std::uint32_t __fastcall action_panel_score_bar_action_score_bars_slot_2(
    const void* receiver, void* unused_edx,
    std::uint32_t unit_index) noexcept;

// Native function 0x00403A85. Compute the receiver-flag-gated third
// action-panel score bar. Its nonzero native branch value is 3 or 4 and its
// result also uses the floored score at receiver+8.
std::uint32_t __fastcall action_panel_score_bar_action_score_bars_slot_3(
    const void* receiver, void* unused_edx,
    std::uint32_t unit_index) noexcept;

std::uint32_t __fastcall action_panel_score_bar_40379b_with_dependencies(
    const void* receiver, void* unused_edx, std::uint32_t unit_index,
    ActionScoreBarDependencies& dependencies) noexcept;
std::uint32_t __fastcall action_panel_score_bar_40397d_with_dependencies(
    const void* receiver, void* unused_edx, std::uint32_t unit_index,
    ActionScoreBarDependencies& dependencies) noexcept;
std::uint32_t __fastcall action_panel_score_bar_403a85_with_dependencies(
    const void* receiver, void* unused_edx, std::uint32_t unit_index,
    ActionScoreBarDependencies& dependencies) noexcept;

}  // namespace caocao::native
