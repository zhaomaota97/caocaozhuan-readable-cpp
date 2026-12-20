#pragma once

#include <cstdint>

namespace caocao::native {

using ActionAvailabilityMarkerEntry = std::uint32_t(__cdecl*)(
    const void* action_record, std::int32_t marker);
using ActionAvailabilitySelectorEntry = std::uint8_t(__cdecl*)(
    const void* action_record, std::uint32_t double_value);
using ActionAvailabilitySubtractEntry = std::uint8_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second);

struct ActionAvailabilityDependencies {
  ActionAvailabilityMarkerEntry marker_present;
  ActionAvailabilitySelectorEntry selector_value;
  ActionAvailabilitySubtractEntry saturating_subtract;
};

ActionAvailabilityDependencies& action_availability_dependencies() noexcept;
void reset_action_availability_dependencies() noexcept;

// Native function 0x0043C738. Convert the unit's selected action record into
// its branch-specific availability value. Marker 0x14 makes the nonzero branch
// return 100; the zero branch caps selector-four values above 50 at 10 and
// otherwise returns the native saturating 60-minus-value difference.
std::uint8_t __fastcall action_availability_value_43c738(
    const void* unit_record, void*, std::uint32_t branch) noexcept;

}  // namespace caocao::native
