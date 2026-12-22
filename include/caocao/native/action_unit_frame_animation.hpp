#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitFrameVoidEntry = void(__cdecl*)() noexcept;
using ActionUnitFrameFastcallVoidEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionUnitFrameDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using ActionUnitFramePredicateEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionUnitFrameFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionUnitFrameCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionUnitFrameSubtractEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using ActionUnitFrameClassCodeEntry = std::uint32_t(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionUnitFrameBitsEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t bits) noexcept;
using ActionUnitFrameLookupEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionUnitFrameCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using ActionUnitFrameBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;
using ActionUnitFrameTileEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;
using ActionUnitFrameMapUnitEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept;
using ActionUnitFrameRenderEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept;
using ActionUnitFrameSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using ActionUnitFrameCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t bytes) noexcept;
using ActionUnitFrameTintEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t tint) noexcept;
using ActionUnitFrameAdjustEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t blue, std::uint8_t green,
    std::uint8_t red) noexcept;
using ActionUnitFrameSelectionEntry = void(__cdecl*)(
    std::uint8_t unit, std::uint8_t mode) noexcept;
using ActionUnitFrameLabelEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow_index) noexcept;
using ActionUnitFramePreviewEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t operation) noexcept;

struct ActionUnitFrameAnimationDependencies {
  ActionUnitFramePredicateEntry actor_default_set;
  ActionUnitFramePredicateEntry actor_class_two_or_four;
  ActionUnitFrameCoordinateEntry coordinates_render_campaign_transition_second_page;
  ActionUnitFrameFieldEntry camera_x_animate_action_unit_frames;
  ActionUnitFrameFieldEntry camera_y_animate_action_unit_frames;
  ActionUnitFrameFieldEntry action_value_animate_action_unit_frames;
  ActionUnitFrameSubtractEntry saturating_subtract_calculate_action_growth_4089cb_with_dependencies;
  ActionUnitFrameFieldEntry unit_class_action_panel_initialize_dependencies;
  ActionUnitFrameFieldEntry action_score_action_unit_frame_animation_dependencies;
  ActionUnitFrameClassCodeEntry unit_class_code;
  ActionUnitFrameBitsEntry set_bits_action_restore_unit_dependencies;
  ActionUnitFrameFastcallVoidEntry increment_record_frame;
  ActionUnitFrameDeadlineEntry set_deadline;
  ActionUnitFrameVoidEntry wait_animate_action_unit_frames;
  ActionUnitFrameVoidEntry retain_frame;
  ActionUnitFrameVoidEntry release_frame;
  ActionUnitFrameLookupEntry lookup_container_render_map_region;
  ActionUnitFrameCaptureEntry capture_surface_animate_action_unit_frames;
  ActionUnitFrameBitmapEntry draw_map_bitmap;
  ActionUnitFrameTileEntry draw_tile;
  ActionUnitFrameMapUnitEntry draw_map_unit;
  ActionUnitFrameRenderEntry render_image;
  ActionUnitFrameSoundEntry play_sound;
  ActionUnitFrameCopyEntry copy_preview_action_special_image;
  ActionUnitFrameTintEntry tint_animate_action_unit_frames;
  ActionUnitFrameAdjustEntry adjust_action_unit_frame_animation_dependencies;
  ActionUnitFrameSelectionEntry select_unit_render_action_panel;
  ActionUnitFrameLabelEntry draw_label;
  ActionUnitFramePreviewEntry update_preview;
};

ActionUnitFrameAnimationDependencies&
action_unit_frame_animation_dependencies() noexcept;
void reset_action_unit_frame_animation_dependencies() noexcept;

// Native function 0x004044E9. Run the fixed twenty-seven-frame combat/action
// sequence: capture both 64-pixel sprites, dispatch the nine native frame
// branches, expand six deferred death frames, render target overlays and
// labels, then wait one timing unit and pump the message loop for every frame.
void __fastcall animate_action_unit_frames(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
