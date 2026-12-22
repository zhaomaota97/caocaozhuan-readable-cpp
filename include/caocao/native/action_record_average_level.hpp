#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordConfigurationClearEntry = bool (__cdecl*)(
    std::uint32_t index) noexcept;
using ActionRecordLevelEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;

struct ActionRecordAverageLevelDependencies {
  ActionRecordConfigurationClearEntry configuration_clear_41a190;
  ActionRecordLevelEntry record_level_4065d0;
};

ActionRecordAverageLevelDependencies&
action_record_average_level_dependencies() noexcept;
void reset_action_record_average_level_dependencies() noexcept;

// Native function 0x0040C14F. Scan all 26 action records, append the level byte
// of every record whose configuration predicate is clear, descending bubble
// sort that collected array, add at most the first 15 entries to the sort
// scratch value without clearing it first, and return one for an empty set or
// an average below two; otherwise return the low byte of the unsigned average.
std::uint8_t average_action_record_level_40c14f() noexcept;

}  // namespace caocao::native
