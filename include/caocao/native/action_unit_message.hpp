#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitMessageClassEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitMessageRandomEntry = std::uint32_t(__cdecl*)(
    std::uint32_t limit) noexcept;
using ActionUnitMessageRecordEntry = void(__cdecl*)(
    void* destination, std::uint32_t record_index) noexcept;

struct ActionUnitMessageDependencies {
  ActionUnitMessageClassEntry class_byte_40dfd0;
  ActionUnitMessageRandomEntry random_modulo_47fb13;
  ActionUnitMessageRecordEntry load_record_40bf56;
};

ActionUnitMessageDependencies& action_unit_message_dependencies() noexcept;
void reset_action_unit_message_dependencies() noexcept;

// Native function 0x0040C02F. Select a fixed direct unit-message record or a
// class/random record, then copy the record to the caller while translating the
// literal two-byte sequence backslash+n into a newline.
void __cdecl format_action_unit_message_40c02f(
    std::uint8_t* output, std::uint32_t unit) noexcept;

}  // namespace caocao::native
