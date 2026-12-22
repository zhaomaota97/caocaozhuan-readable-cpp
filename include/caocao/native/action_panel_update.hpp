#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using ActionPanelScoreUpdateFillEntry = void*(__cdecl*)(
    void* destination, std::size_t count, int value) noexcept;
using ActionPanelScoreUpdateUnitRecordEntry = const void*(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionPanelScoreUpdateFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelScoreUpdateMarkerEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using ActionPanelScoreUpdateCombatScoreEntry = std::uint32_t(__fastcall*)(
    const void* source_record, void* unused_edx, const void* target_record,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept;
using ActionPanelScoreUpdateRatioEntry = std::uint32_t(__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using ActionPanelScoreUpdateRandomEntry = std::uint8_t(__cdecl*)(
    std::uint32_t threshold) noexcept;
using ActionPanelScoreUpdateScoreBarEntry = std::uint32_t(__fastcall*)(
    const void* receiver, void* unused_edx,
    std::uint32_t unit_index) noexcept;
using ActionPanelScoreUpdateGlobalEntry = std::uint32_t(__cdecl*)() noexcept;

struct ActionPanelScoreUpdateDependencies {
  ActionPanelScoreUpdateFillEntry fill_47fd13;
  ActionPanelScoreUpdateUnitRecordEntry unit_record_4b2c50;
  ActionPanelScoreUpdateFieldEntry class_id_45f670;
  ActionPanelScoreUpdateMarkerEntry record_has_marker_407a09;
  ActionPanelScoreUpdateCombatScoreEntry combat_score_43bc4b;
  ActionPanelScoreUpdateFieldEntry attack_value_472c90;
  ActionPanelScoreUpdateFieldEntry movement_value_472840;
  ActionPanelScoreUpdateRatioEntry marker_ratio_405d69;
  ActionPanelScoreUpdateRandomEntry random_less_than_47fb32;
  ActionPanelScoreUpdateScoreBarEntry score_bar_40379b;
  ActionPanelScoreUpdateScoreBarEntry score_bar_40397d;
  ActionPanelScoreUpdateScoreBarEntry score_bar_403a85;
  ActionPanelScoreUpdateGlobalEntry read_global_492e04;
};

ActionPanelScoreUpdateDependencies&
action_panel_score_update_dependencies() noexcept;
void reset_action_panel_score_update_dependencies() noexcept;

// Native function 0x00405E03. Clear the attack and movement candidate lanes,
// then score every candidate through combat score, the index-zero random
// multiplier, the ':' and '<' markers, the attack/movement caps, and the three
// panel score bars while preserving the native field-read order.
void __fastcall update_action_panel_405e03(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
