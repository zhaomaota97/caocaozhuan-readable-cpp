#pragma once

#include <cstdint>

namespace caocao::native {

using ActionAvailabilityMarkerEntry = std::uint32_t(__cdecl*)(
    const void* action_record, std::int32_t marker);
using ActionAvailabilitySelectorEntry = std::uint8_t(__cdecl*)(
    const void* action_record, std::uint32_t double_value);
using ActionAvailabilitySubtractEntry = std::uint8_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second);
using ActionAvailabilityConfigurationEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionAvailabilityMaskEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionAvailabilitySpecialEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionAvailabilityValueEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx,
    std::uint32_t branch) noexcept;
using ActionAvailabilityRandomEntry = std::uint8_t(__cdecl*)(
    std::uint32_t threshold) noexcept;
using ActionAvailabilityUpdateEntry = void(__cdecl*)(
    void* context, std::uint32_t unit_identity, std::uint8_t group,
    std::uint8_t code, std::int32_t enabled) noexcept;

struct ActionAvailabilityDependencies {
  ActionAvailabilityMarkerEntry marker_present;
  ActionAvailabilitySelectorEntry selector_value;
  ActionAvailabilitySubtractEntry saturating_subtract;
};

struct ActionAvailabilityDispatchDependencies {
  ActionAvailabilityConfigurationEntry configuration_type;
  ActionAvailabilityMaskEntry test_mask;
  ActionAvailabilitySpecialEntry special_action;
  ActionAvailabilityValueEntry availability;
  ActionAvailabilityRandomEntry random_below;
  ActionAvailabilitySubtractEntry saturating_subtract;
  ActionAvailabilityUpdateEntry update_action;
};

ActionAvailabilityDependencies& action_availability_dependencies() noexcept;
void reset_action_availability_dependencies() noexcept;
ActionAvailabilityDispatchDependencies&
action_availability_dispatch_dependencies() noexcept;
void reset_action_availability_dispatch_dependencies() noexcept;

// Native function 0x0043C738. Convert the unit's selected action record into
// its branch-specific availability value. Marker 0x14 makes the nonzero branch
// return 100; the zero branch caps selector-four values above 50 at 10 and
// otherwise returns the native saturating 60-minus-value difference.
std::uint8_t __fastcall action_availability_value_43c738(
    const void* unit_record, void*, std::uint32_t branch) noexcept;

// Native function 0x0043C7D6. Add the available action commands to the unit
// action mask. Configuration type 2 is required. A present special action
// short-circuits evaluation with command 0x9e; the remaining command branches
// are gated by unit mask bits 2, 4, 8 and 0x10 and the native probability check.
void __fastcall add_available_actions_43c7d6(
    const void* unit_record, void* unused_edx) noexcept;

// Native function 0x0043C975. Advance the six action-slot bytes at unit
// offsets 0x18..0x1D. Slots below two advance to the next state; state four is
// reset through the low-availability command roll, state two through the
// high-availability roll, and states five and above decrement.
void __fastcall cycle_unit_action_slots_43c975(
    const void* unit_record, void* unused_edx) noexcept;

}  // namespace caocao::native
