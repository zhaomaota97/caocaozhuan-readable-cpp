#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitPreviewAdvanceEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t selected_index) noexcept;
using ActionUnitPreviewCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitPreviewCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using ActionUnitPreviewFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionUnitPreviewDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using ActionUnitPreviewWaitEntry = void(__cdecl*)() noexcept;
using ActionUnitPreviewFrameEntry = void(__cdecl*)() noexcept;
using ActionUnitPreviewTileEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;
using ActionUnitPreviewMapUnitEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept;
using ActionUnitPreviewLookupEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionUnitPreviewImageEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept;
using ActionUnitPreviewLabelEntry = void(__cdecl*)(
    std::uint32_t unit_index, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow_index) noexcept;
using ActionUnitPreviewSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using ActionUnitPreviewSubtractEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using ActionUnitPreviewScoreEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitPreviewBitsEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t bits) noexcept;

struct ActionUnitPreviewSequenceDependencies {
  ActionUnitPreviewAdvanceEntry preview_special_403d85;
  ActionUnitPreviewCoordinateEntry record_coordinates_403360;
  ActionUnitPreviewCopyEntry copy_coordinates_4065a0;
  ActionUnitPreviewFieldEntry camera_x_451a93;
  ActionUnitPreviewFieldEntry camera_y_451aa4;
  ActionUnitPreviewDeadlineEntry set_deadline_403340;
  ActionUnitPreviewWaitEntry wait_42c4e0;
  ActionUnitPreviewFrameEntry retain_frame_41e5db;
  ActionUnitPreviewTileEntry draw_tile_4036f9;
  ActionUnitPreviewFieldEntry action_value_472c90;
  ActionUnitPreviewMapUnitEntry draw_map_unit_43eb1f;
  ActionUnitPreviewLookupEntry lookup_container_47fa40;
  ActionUnitPreviewImageEntry render_image_45137c;
  ActionUnitPreviewFrameEntry release_frame_41e5f6;
  ActionUnitPreviewLabelEntry draw_label_44faf1;
  ActionUnitPreviewSoundEntry play_sound_47467a;
  ActionUnitPreviewFieldEntry unit_class_45f670;
  ActionUnitPreviewSubtractEntry saturating_subtract_47fa9e;
  ActionUnitPreviewScoreEntry action_score_40721b;
  ActionUnitPreviewBitsEntry set_bits_442718;
};

ActionUnitPreviewSequenceDependencies&
action_unit_preview_sequence_dependencies() noexcept;
void reset_action_unit_preview_sequence_dependencies() noexcept;

// Native function 0x00404186. Iterate the byte list at receiver+0x10, refresh
// each selected unit's special image and camera-relative tile, then perform the
// operation-specific render: action preview 0x11 with timed labels and sound,
// action availability 0x19 with the native score threshold flag, or no render
// for every other operation. The selected byte is restored to list entry zero
// before return.
void __fastcall update_action_unit_preview_404186(
    void* receiver, void* unused_edx, std::uint32_t operation) noexcept;

}  // namespace caocao::native
