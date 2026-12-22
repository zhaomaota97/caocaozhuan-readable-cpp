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
  ActionUnitPreviewAdvanceEntry preview_special;
  ActionUnitPreviewCoordinateEntry record_coordinates;
  ActionUnitPreviewCopyEntry copy_coordinates;
  ActionUnitPreviewFieldEntry camera_x_animate_action_unit_frames;
  ActionUnitPreviewFieldEntry camera_y_animate_action_unit_frames;
  ActionUnitPreviewDeadlineEntry set_deadline;
  ActionUnitPreviewWaitEntry wait_animate_action_unit_frames;
  ActionUnitPreviewFrameEntry retain_frame;
  ActionUnitPreviewTileEntry draw_tile;
  ActionUnitPreviewFieldEntry action_value_animate_action_unit_frames;
  ActionUnitPreviewMapUnitEntry draw_map_unit;
  ActionUnitPreviewLookupEntry lookup_container_render_map_region;
  ActionUnitPreviewImageEntry render_image;
  ActionUnitPreviewFrameEntry release_frame;
  ActionUnitPreviewLabelEntry draw_label;
  ActionUnitPreviewSoundEntry play_sound;
  ActionUnitPreviewFieldEntry unit_class_action_panel_initialize_dependencies;
  ActionUnitPreviewSubtractEntry saturating_subtract_calculate_action_growth_4089cb_with_dependencies;
  ActionUnitPreviewScoreEntry action_score_action_unit_frame_animation_dependencies;
  ActionUnitPreviewBitsEntry set_bits_action_restore_unit_dependencies;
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
void __fastcall update_action_unit_preview(
    void* receiver, void* unused_edx, std::uint32_t operation) noexcept;

}  // namespace caocao::native
