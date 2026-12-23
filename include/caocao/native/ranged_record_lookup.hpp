#pragma once

#include <cstdint>

namespace caocao::native {

struct RangedRecord {
  std::uint32_t value;
  std::int32_t lower;
  std::int32_t upper;
  std::uint32_t payload0;
  std::uint32_t payload1;
};

static_assert(sizeof(RangedRecord) == 0x14);

struct RangedRecordTable {
  std::uint32_t unknown0;
  std::uint32_t unknown1;
  std::uint32_t unknown2;
  std::uint32_t count;
  RangedRecord* records;
};

using InvalidParameterEntry = void(__cdecl*)() noexcept;

InvalidParameterEntry& invalid_parameter_dependencies() noexcept;
void reset_invalid_parameter_dependencies() noexcept;

// Scan backwards from table->count for the requested number of records whose
// signed (lower, upper] range contains the value. Publish the resulting lower
// index and previous boundary, call the invalid-parameter hook at the native
// sentinel and final validation points, and return the record at the published
// lower index.
RangedRecord* __cdecl find_ranged_record(
    RangedRecordTable* table, std::int32_t remaining, std::int32_t value,
    std::int32_t* first_index, std::int32_t* boundary) noexcept;

}  // namespace caocao::native
