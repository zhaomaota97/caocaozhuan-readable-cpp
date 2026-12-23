#pragma once

#include <cstdint>

namespace caocao::native {

using PackedConfigurationSelectEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using PackedConfigurationIdentifierEntry = std::uint32_t (__cdecl*)(
    std::uint32_t) noexcept;
using PackedConfigurationRecordEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t*, std::uint32_t) noexcept;

struct PackedConfigurationOverrideDependencies {
  PackedConfigurationSelectEntry select_packed_value;
  PackedConfigurationIdentifierEntry read_record_identifier;
  PackedConfigurationRecordEntry resolve_record;
};

PackedConfigurationOverrideDependencies&
packed_configuration_override_dependencies() noexcept;
void reset_packed_configuration_override_dependencies() noexcept;

// Read packed selectors 2, 0x3B, 0x49, 0x3C, 0x49 and 0x3D in order. Any low
// word 0x8000 returns five immediately. A selector-two low word 0xFFFF, or one
// above 0x1FF, returns zero. Normalize the other 0xFFFF words to zero, scan
// configuration records 0x0F through 0x72 for a dword identifier equal to the
// selector-two word, and return zero when absent. On a match write the low
// bytes of the selector-0x3B, selector-0x3C and selector-0x3D words to record
// dword fields +0x14/+0x18/+0x1C and the two selector-0x49 bytes to +0x20 and
// +0x21, then return one.
std::uint32_t __cdecl apply_packed_configuration_override(
    void* packed_command) noexcept;
std::uint32_t __cdecl apply_packed_configuration_override_with_hooks(
    void* packed_command,
    const PackedConfigurationOverrideDependencies& hooks) noexcept;

}  // namespace caocao::native
