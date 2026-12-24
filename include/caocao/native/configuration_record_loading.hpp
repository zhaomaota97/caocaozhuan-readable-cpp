#pragma once

#include <cstdint>

namespace caocao::native {

using ConfigurationPackedReader = std::uint32_t(__fastcall*)(
    void* stream, void* unused_edx, std::uint32_t selector) noexcept;
using ConfigurationTrimmedStatistic = std::uint32_t(__fastcall*)(
    void* unused_receiver, void* unused_edx) noexcept;
using ConfigurationRecordLookup = std::uint8_t* (__cdecl*)(
    std::uint8_t* base, std::uint32_t index) noexcept;
using ConfigurationKindFlags = std::uint32_t(__cdecl*)(
    std::uint8_t kind) noexcept;
using ConfigurationClampedAdd = std::uint32_t(__cdecl*)(
    std::uint8_t amount, std::uint8_t value,
    std::uint8_t limit) noexcept;
using ConfigurationSaturatingSubtract = std::uint8_t(__cdecl*)(
    std::uint8_t value, std::uint8_t amount) noexcept;

struct ConfigurationRecordLoadingDependencies {
  ConfigurationPackedReader read_packed;
  ConfigurationTrimmedStatistic trimmed_statistic;
  ConfigurationRecordLookup record_at;
  ConfigurationKindFlags kind_flags;
  ConfigurationClampedAdd clamped_add;
  ConfigurationSaturatingSubtract saturating_subtract;
  std::uint8_t* class_bias;
};

ConfigurationRecordLoadingDependencies&
configuration_record_loading_dependencies() noexcept;
void reset_configuration_record_loading_dependencies() noexcept;

// Load records 0x0F through 0x22 from the packed class stream.
std::uint32_t __cdecl load_class_configuration_records(void* stream) noexcept;

// Load records 0x23 through 0x72 from the packed unit stream.
std::uint32_t __cdecl load_unit_configuration_records(void* stream) noexcept;

}  // namespace caocao::native
