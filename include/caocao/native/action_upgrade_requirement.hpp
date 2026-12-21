#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRequirementByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionRequirementIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using ActionRequirementMaskEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionRequirementTitleEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept;

struct ActionUpgradeRequirementDependencies {
  ActionRequirementByteEntry item_condition;
  ActionRequirementIndexEntry action_record_index;
  ActionRequirementByteEntry action_level;
  ActionRequirementByteEntry action_source;
  ActionRequirementMaskEntry test_unit_bits;
  ActionRequirementByteEntry state_byte;
  ActionRequirementTitleEntry dispatch_error;
};

ActionUpgradeRequirementDependencies&
action_upgrade_requirement_dependencies() noexcept;
void reset_action_upgrade_requirement_dependencies() noexcept;

// Native function 0x0041C4E9. Resolve the item entry condition and selected
// unit action record, then return one only when the native upgrade requirement
// is satisfied. A nonzero suppress_errors argument skips the native state-bit
// checks for conditions 0x41..0x45 and suppresses all error-title dispatches.
std::uint32_t __cdecl upgrade_action_availability_41c4e9(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress_errors) noexcept;

}  // namespace caocao::native
