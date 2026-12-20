#pragma once

#include <cstdint>

namespace caocao::native {

using ActionConditionBandEntry = std::uint32_t (__fastcall*)(
    const void* condition_record) noexcept;
using ActionConfigurationClearEntry = std::int32_t (__cdecl*)(
    std::uint32_t index) noexcept;
using ActionRecordTripleEntry = std::uint32_t (__fastcall*)(
    const void* action_record, void* unused, std::uint32_t index) noexcept;

struct ActionRecordCountDependencies {
  ActionConditionBandEntry condition_band;
  ActionConfigurationClearEntry configuration_clear;
  ActionRecordTripleEntry record_triple;
};

ActionRecordCountDependencies& action_record_count_dependencies() noexcept;
void reset_action_record_count_dependencies() noexcept;

// Native function 0x00467676. Resolve the selected condition record's state
// band, visit exactly 0xAE configured action records, and count low-byte
// matches against the complete 32-bit selection argument.
std::uint8_t __cdecl count_action_records_467676(
    std::uint32_t selection) noexcept;

}  // namespace caocao::native
