#pragma once

#include <cstdint>

namespace caocao::native {

using UnitPropertySelectEntry = std::uint8_t(__fastcall*)(
    void* window_state, void* unused_edx, std::uint32_t unit_argument,
    std::uint32_t range_argument, std::uint32_t interaction_argument,
    std::uint32_t class_argument) noexcept;
using UnitPropertyActionIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using UnitPropertyAvailabilityEntry = std::uint32_t(__cdecl*)(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress_errors) noexcept;
using UnitPropertyRenderEntry = void(__fastcall*)(
    void* object, void* unused_edx, char effect) noexcept;
using UnitPropertyClearEntry = void(__fastcall*)(
    std::uint8_t* unit_record, void* unused_edx,
    std::uint32_t mask) noexcept;

struct UnitPropertyActionDependencies {
  UnitPropertySelectEntry select_unit;
  UnitPropertyActionIndexEntry action_record_index;
  UnitPropertyAvailabilityEntry check_availability;
  UnitPropertyRenderEntry render_effect;
  UnitPropertyClearEntry clear_configuration_bits;
};

UnitPropertyActionDependencies&
unit_property_action_dependencies() noexcept;
void reset_unit_property_action_dependencies() noexcept;

// Native function 0x0041CF61. Select the property target through the native
// map loop, resolve its unit and action records, reject unavailable upgrades,
// render the property effect, and clear the configuration bits associated
// with the selected property command.
void __fastcall prepare_unit_property_action(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
