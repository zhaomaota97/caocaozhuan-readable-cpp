#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordAvailabilitySelectEntry =
    const std::uint8_t* (*)(void* object, std::int32_t index) noexcept;
using ActionRecordAvailabilityPredicateEntry =
    std::uint32_t (*)(void* object, std::int32_t index) noexcept;
using ActionRecordAvailabilityMeasureEntry =
    std::uint32_t (*)(const void* table_entry) noexcept;
using ActionRecordAvailabilityCurrentEntry =
    std::uint32_t (*)(const void* state) noexcept;

struct ActionRecordAvailabilityDependencies {
  ActionRecordAvailabilitySelectEntry select_463f9c;
  ActionRecordAvailabilityPredicateEntry predicate_467146;
  ActionRecordAvailabilityMeasureEntry measure_40e070;
  ActionRecordAvailabilityCurrentEntry current_40e1d0;
};

ActionRecordAvailabilityDependencies&
action_record_availability_dependencies() noexcept;
void reset_action_record_availability_dependencies() noexcept;

// Native function 0x00468C09. A nonnegative action index is available only
// when 0x00467146 accepts it and its byte-indexed cost is not above the shared
// state value. The comparisons are unsigned and negative indices make no calls.
std::uint32_t __fastcall action_record_is_available_468c09(
    void* receiver, void*, std::int32_t index) noexcept;

}  // namespace caocao::native
