#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatusTextRecordDwordEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionStatusTextRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionStatusTextCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionStatusTextOriginEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using ActionStatusTextMaskEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionStatusTextBitsEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionStatusTextRefreshEntry = void(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionStatusTextWaitEntry = void(__cdecl*)() noexcept;
using ActionStatusTextDialogEntry = void(__cdecl*)(
    const std::uint16_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept;

struct ActionStatusTextDisplayDependencies {
  ActionStatusTextRecordDwordEntry identity;
  ActionStatusTextRecordByteEntry state;
  ActionStatusTextCoordinateEntry coordinate_pointer;
  ActionStatusTextOriginEntry set_map_origin;
  ActionStatusTextMaskEntry mask;
  ActionStatusTextBitsEntry clear_bits;
  ActionStatusTextBitsEntry set_bits;
  ActionStatusTextRefreshEntry refresh_action_map;
  ActionStatusTextWaitEntry wait;
  ActionStatusTextDialogEntry display_text;
};

ActionStatusTextDisplayDependencies&
action_status_text_display_dependencies() noexcept;
void reset_action_status_text_display_dependencies() noexcept;

// Scan all 0x73 unit records for the first identity,
// retry with the second identity unless the first result has state two, then
// either display the requested second identity or center the map on the selected
// record and display its own identity. Records carrying both mask bits two and
// four clear bit six around the text and refresh the action map before and after.
void __fastcall display_action_status_text(
    void* receiver, void* unused_edx, const std::uint16_t* text,
    std::int32_t first_identity,
    std::uint32_t second_identity) noexcept;

}  // namespace caocao::native
