#pragma once

#include <cstdint>

namespace caocao::native {

using EligibilityRecordValidationEntry = std::uint32_t(__cdecl*)(
    std::uint8_t action, std::uint32_t unit,
    std::int32_t show_message) noexcept;
using EligibilityTargetValidationEntry = std::uint32_t(__cdecl*)(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept;
using EligibilityObjectByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct ActionEligibilityDependencies {
  EligibilityRecordValidationEntry validate_record;
  EligibilityTargetValidationEntry validate_target;
  EligibilityObjectByteEntry action_state;
  EligibilityObjectByteEntry unit_is_friendly;
};

ActionEligibilityDependencies& action_eligibility_dependencies() noexcept;
void reset_action_eligibility_dependencies() noexcept;

std::uint32_t __cdecl can_execute_action_4390ef(
    std::uint8_t unit, std::uint8_t target,
    std::uint8_t action) noexcept;

}  // namespace caocao::native
