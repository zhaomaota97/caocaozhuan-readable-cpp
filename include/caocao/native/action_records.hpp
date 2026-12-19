#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionUnitFieldEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;

struct ActionRecordDependencies {
  ActionRecordByteEntry record_byte_2c;
  ActionUnitFieldEntry unit_field_00;
};

ActionRecordDependencies& action_record_dependencies() noexcept;
void reset_action_record_dependencies() noexcept;

// Native function 0x0043E3F0. The shipped function returns the selected
// record byte in AL while the upper 24 EAX bits retain the low pointer bits.
std::uint32_t __fastcall selected_action_record_byte_43e3f0(
    const std::int32_t* selection) noexcept;

// Native function 0x0043E4D6. A match returns its index in AL and preserves
// the matched 32-bit field in the upper 24 EAX bits; no match returns 0xFF.
std::uint32_t __cdecl unit_index_by_field_43e4d6(
    std::uint32_t value) noexcept;

}  // namespace caocao::native
