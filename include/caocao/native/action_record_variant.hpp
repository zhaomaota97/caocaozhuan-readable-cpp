#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordVariantRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionRecordVariantMarkerPresenceEntry = std::uint32_t(__fastcall*)(
    void* action_record, void* unused_edx, std::int32_t marker) noexcept;
using ActionRecordVariantMarkerValueEntry = std::uint8_t(__fastcall*)(
    void* action_record, void* unused_edx, std::int32_t marker) noexcept;
using ActionRecordVariantClassByteEntry = std::uint8_t(__fastcall*)(
    const void* class_record, void* unused_edx) noexcept;

struct ActionRecordVariantDependencies {
  ActionRecordVariantRecordByteEntry record_byte_2b;
  ActionRecordVariantMarkerPresenceEntry marker_present;
  ActionRecordVariantMarkerValueEntry marker_value;
  ActionRecordVariantClassByteEntry class_table_byte;
};

ActionRecordVariantDependencies&
action_record_variant_dependencies() noexcept;
void reset_action_record_variant_dependencies() noexcept;

// Native function 0x0041DF70. Select the 0x48-byte action record from the
// unit record's first dword and return that record's offset 0x2B byte.
std::uint8_t __fastcall action_record_class_41df70(
    const void* unit_record, void* unused_edx) noexcept;

// Native function 0x0043F8BE. Return marker 0x2A when present; otherwise use
// the action class to select one byte from the 0x1B-byte class table.
std::uint8_t __fastcall action_record_variant_43f8be(
    const std::uint32_t* unit_record, void* unused_edx) noexcept;

}  // namespace caocao::native
