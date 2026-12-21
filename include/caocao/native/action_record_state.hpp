#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordStateByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionRecordStateMarkerPresenceEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using ActionRecordStateMarkerValueEntry = std::uint8_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using ActionRecordStateStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;

struct ActionRecordStateDependencies {
  ActionRecordStateByteEntry record_class;
  ActionRecordStateMarkerPresenceEntry marker_present;
  ActionRecordStateMarkerValueEntry marker_value;
  ActionRecordStateByteEntry record_state;
  ActionRecordStateStoreEntry store_state;
  ActionRecordStateByteEntry special_class;
};

ActionRecordStateDependencies& action_record_state_dependencies() noexcept;
void reset_action_record_state_dependencies() noexcept;

// Native function 0x00407818. Class values 0x10 and 0x11 return one, class
// 0x2B returns four, and every other class falls back to marker 0x2B.
std::uint8_t __fastcall action_record_special_class_407818(
    const void* record, void* unused_edx) noexcept;

// Native function 0x0043F917. Resolve the selected action record from the
// unit's first dword and return the byte produced by 0x00407818. The final
// wrapper name retains the historical Ghidra signature, but the native AL
// value survives 0x0043F917 and is consumed by 0x0045533D.
std::uint8_t __fastcall action_record_special_class_discarded_43f917(
    const std::uint32_t* unit_record) noexcept;

// Native function 0x0043F935. Preserve state 0 and 0xFF; for every other
// action-record state byte store 0xFF and return it.
std::uint8_t __fastcall action_record_state_or_invalidate_43f935(
    const std::uint32_t* unit_record) noexcept;

// Native function 0x0043F98E. Update one of the six state bytes at object
// offsets 0x18..0x1D according to its current low range and the enabled flag.
void __fastcall action_set_direction_state_43f98e(
    void* object, void* unused_edx, std::uint8_t index,
    std::int32_t enabled) noexcept;

}  // namespace caocao::native
