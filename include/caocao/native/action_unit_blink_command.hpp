#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitBlinkPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitBlinkConfigurationEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionUnitBlinkRecordIdentityEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitBlinkByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitBlinkPositionEntry = const std::uint16_t*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitBlinkFocusEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using ActionUnitBlinkRecordActionEntry = void(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using ActionUnitBlinkSelectEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t index) noexcept;
using ActionUnitBlinkDelayEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t delay) noexcept;
using ActionUnitBlinkTickEntry = void(__cdecl*)() noexcept;

struct ActionUnitBlinkCommandDependencies {
  ActionUnitBlinkPackedValueEntry select_value;
  ActionUnitBlinkConfigurationEntry configuration_is_three;
  ActionUnitBlinkRecordIdentityEntry record_identity;
  ActionUnitBlinkByteEntry configuration_byte;
  ActionUnitBlinkPositionEntry record_position;
  ActionUnitBlinkFocusEntry focus_position;
  ActionUnitBlinkRecordActionEntry prepare_record;
  ActionUnitBlinkSelectEntry select_unit;
  ActionUnitBlinkRecordActionEntry draw_record;
  ActionUnitBlinkDelayEntry delay;
  ActionUnitBlinkTickEntry tick;
  ActionUnitBlinkRecordActionEntry finish;
};

ActionUnitBlinkCommandDependencies&
action_unit_blink_command_dependencies() noexcept;
void reset_action_unit_blink_command_dependencies() noexcept;

// Read selector 2, requiring mode three and rejecting the low-word 0xFFFF
// identity or a value rejected by the native signed 0x200 comparison. Scan the
// 0x73 fixed unit records for the first whose first dword equals the identity
// low word and whose byte at offset 0x0C is configuration type two. Focus its
// byte-packed position, prepare it, then alternate selection between the record
// index and 0xFF six times with matching draws, delays and ticks before
// finishing. Return one only on a hit.
std::uint32_t __cdecl dispatch_action_unit_blink_command(
    void* command) noexcept;

}  // namespace caocao::native
