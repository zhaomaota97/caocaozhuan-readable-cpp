#pragma once

#include <cstdint>

namespace caocao::native {

using ActionGrowthIndexedByteEntry = std::uint8_t(__fastcall*)(
    const void* row, void* unused_edx, std::uint32_t index) noexcept;
using ActionGrowthTierEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionGrowthSubtractEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value, std::uint32_t amount) noexcept;

struct ActionGrowthAccumulatorDependencies {
  ActionGrowthIndexedByteEntry indexed_byte_action_growth_accumulator_dependencies;
  ActionGrowthTierEntry tier;
  ActionGrowthSubtractEntry saturating_subtract_calculate_action_growth_4089cb_with_dependencies;
};

ActionGrowthAccumulatorDependencies&
action_growth_accumulator_dependencies() noexcept;
void reset_action_growth_accumulator_dependencies() noexcept;

// Native function 0x004089CB. Accumulate the current training row plus the
// already completed row segments selected by the record class remainder.
std::int32_t __fastcall calculate_action_growth(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;

std::int32_t __fastcall calculate_action_growth_4089cb_with_dependencies(
    const void* record, void* unused_edx, std::uint32_t index,
    const ActionGrowthAccumulatorDependencies& dependencies) noexcept;

}  // namespace caocao::native
