#pragma once

#include <cstdint>

namespace caocao::native {

using CostClassEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using CostClassByteEntry = std::uint8_t (__fastcall*)(
    const void* class_row, void* unused_edx, std::uint32_t index) noexcept;
using CostMarkerEntry = std::uint32_t (__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;

struct ActionCostDependencies {
  CostClassEntry action_class;
  CostClassByteEntry class_byte;
  CostMarkerEntry marker_present;
};

ActionCostDependencies& action_cost_dependencies() noexcept;
void reset_action_cost_dependencies() noexcept;

// Native function 0x0043F7CF. Select a movement-cost byte from the acting
// unit's class row, clamp unavailable classes to 0xFF and replace any defined
// cost with one when the selected action record carries marker 0x22.
std::uint8_t __fastcall action_movement_cost_43f7cf(
    const void* object, void* unused_edx, std::uint32_t action) noexcept;

}  // namespace caocao::native
