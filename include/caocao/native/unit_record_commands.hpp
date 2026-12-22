#pragma once

#include <cstdint>

namespace caocao::native {

using UnitRecordCommandSelectorEntry = std::uint32_t(__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using UnitRecordCommandModeEntry = bool(__cdecl*)() noexcept;
using UnitRecordCommandEffectEntry = void(__cdecl*)(
    std::uint32_t first, std::int32_t second,
    std::uint32_t third) noexcept;
using UnitRecordCommandValueEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;

struct UnitRecordCommandDependencies {
  UnitRecordCommandSelectorEntry read_selector;
  UnitRecordCommandModeEntry mode_is_current;
  UnitRecordCommandEffectEntry apply_effect;
  UnitRecordCommandValueEntry store_clamped_value;
  UnitRecordCommandValueEntry add_to_clamped_value;
  UnitRecordCommandValueEntry subtract_from_clamped_value;
  UnitRecordCommandValueEntry set_configuration_byte_06;
  UnitRecordCommandValueEntry set_configuration_byte_12;
  UnitRecordCommandValueEntry add_loyalty;
  UnitRecordCommandValueEntry subtract_loyalty;
};

UnitRecordCommandDependencies&
unit_record_command_dependencies() noexcept;
void reset_unit_record_command_dependencies() noexcept;

// Read selectors 2, 0x0E and 0x3E. Reject each 0x8000 selector word with
// five; return one for a 0xFFFF first word; substitute 0xFF and zero for the
// second and third words; and, only while the configuration mode predicate is
// false, apply the first word and the normalized remaining words.
std::uint32_t __cdecl apply_unit_effect_command(
    void* command_stream) noexcept;

// Read selectors 0x28, 0x34 and 4 and dispatch the selected clamped-value or
// loyalty-gauge operation. Preserve the native short-circuit order and return
// five only for the selector and operation values rejected by the original.
std::uint32_t __cdecl apply_unit_value_command(
    void* command_stream) noexcept;

}  // namespace caocao::native
