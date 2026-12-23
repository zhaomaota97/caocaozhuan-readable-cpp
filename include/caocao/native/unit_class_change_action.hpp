#pragma once

#include <cstdint>

namespace caocao::native {

using UnitClassChangeSelectEntry = std::uint8_t(__fastcall*)(
    void* window_state, void* unused_edx, std::uint32_t unit_argument,
    std::uint32_t range_argument, std::uint32_t interaction_argument,
    std::uint32_t class_argument) noexcept;
using UnitClassChangeActionIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using UnitClassChangeAvailabilityEntry = std::uint32_t(__cdecl*)(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress_errors) noexcept;
using UnitClassChangeReadEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t offset) noexcept;
using UnitClassChangeSelectorEntry = std::uint8_t(__fastcall*)(
    const void* action_record, void* unused_edx, std::uint32_t offset,
    std::uint32_t double_value) noexcept;
using UnitClassChangeStoreEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint32_t offset,
    std::uint32_t value) noexcept;
using UnitClassChangeRenderEntry = void(__fastcall*)(
    void* object, void* unused_edx, char effect) noexcept;
using UnitClassChangeSaturatingSumEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept;
using UnitClassChangeDirectionEntry = void(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint8_t index,
    std::int32_t enabled) noexcept;

struct UnitClassChangeActionDependencies {
  UnitClassChangeSelectEntry select_unit;
  UnitClassChangeActionIndexEntry action_record_index;
  UnitClassChangeAvailabilityEntry check_availability;
  UnitClassChangeReadEntry read_byte;
  UnitClassChangeSelectorEntry query_selector;
  UnitClassChangeStoreEntry store_byte;
  UnitClassChangeRenderEntry render_effect;
  UnitClassChangeSaturatingSumEntry saturating_sum;
  UnitClassChangeDirectionEntry set_direction;
};

UnitClassChangeActionDependencies&
unit_class_change_action_dependencies() noexcept;
void reset_unit_class_change_action_dependencies() noexcept;

// Select a class-change target, resolve its unit and action records, verify the
// upgrade action, sample the command-specific action and selector bytes, render
// the matching class-change effect, then commit the item-scaled action and
// selector values together with the native direction state.
void __fastcall prepare_unit_class_change_action(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
