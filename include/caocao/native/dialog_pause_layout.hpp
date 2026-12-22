#pragma once

#include <cstdint>

namespace caocao::native {

using DialogPauseLayoutFindUnitEntry = std::uint8_t(__fastcall*)(
    const std::uint16_t* action_record, void* unused_edx) noexcept;
using DialogPauseLayoutDimensionEntry = std::uint32_t(__fastcall*)(
    const void* layout, void* unused_edx) noexcept;
using DialogPauseLayoutMaskEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx,
    std::uint32_t mask) noexcept;

struct DialogPauseLayoutDependencies {
  DialogPauseLayoutDimensionEntry width_455e44;
  DialogPauseLayoutDimensionEntry height_455e6b;
  DialogPauseLayoutFindUnitEntry find_unit_index;
  DialogPauseLayoutMaskEntry byte_mask_is_set;
};

using DialogPauseFinalizeRefreshEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t requested_state) noexcept;
using DialogPauseFinalizeCursorEntry = void(__cdecl*)(
    std::uint32_t iterations) noexcept;
using DialogPauseFinalizeMapEntry = void(__fastcall*)(
    void* layout, void* unused_edx) noexcept;
using DialogPauseFinalizeAudioEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t track) noexcept;
using DialogPauseFinalizeStateEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using DialogPauseFinalizeCardEntry = void(__cdecl*)(
    std::uint32_t unit_index, std::uint32_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept;
using DialogPauseFinalizeByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using DialogPauseFinalizeDigitEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value,
    std::int32_t refresh) noexcept;

struct DialogPauseFinalizeDependencies {
  DialogPauseFinalizeRefreshEntry refresh_image;
  DialogPauseFinalizeCursorEntry hold_cursor;
  DialogPauseFinalizeMapEntry refresh_map;
  DialogPauseFinalizeAudioEntry forward_audio;
  DialogPauseFinalizeStateEntry is_record_byte_zero;
  DialogPauseFinalizeCardEntry draw_unit_card;
  DialogPauseFinalizeByteEntry record_byte;
  DialogPauseFinalizeDigitEntry set_action_digit;
};

DialogPauseLayoutDependencies& dialog_pause_layout_dependencies() noexcept;
void reset_dialog_pause_layout_dependencies() noexcept;
DialogPauseFinalizeDependencies&
dialog_pause_finalize_dependencies() noexcept;
void reset_dialog_pause_finalize_dependencies() noexcept;

// Native function 0x004495F8. Resolve both action and unit records, derive
// the pause/dialog rectangles from the signed 0x30-cell layout dimensions,
// retain the native byte narrowing and truncating signed halving, and return
// zero before any unit-dependent fields are initialized when either lookup is
// absent.
std::uint32_t __fastcall initialize_dialog_pause_layout(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x004498E0. Clear the two action images, release the pause
// state, run the 30-iteration cursor hold, refresh the visible map, select the
// receiver's CD track, and conditionally refresh the second action card and
// digit when its record byte five is zero.
void __fastcall finalize_dialog_pause_layout(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
