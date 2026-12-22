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
  ActionUnitFramePredicateEntry actor_default_set_4400e1;
  ActionUnitFramePredicateEntry actor_class_two_or_four_4400a2;
  ActionUnitFrameCoordinateEntry coordinates_403360;
  ActionUnitFrameFieldEntry camera_x_451a93;
  ActionUnitFrameFieldEntry camera_y_451aa4;
  ActionUnitFrameFieldEntry action_value_472c90;
  ActionUnitFrameSubtractEntry saturating_subtract_47fa9e;
  ActionUnitFrameFieldEntry unit_class_45f670;
  ActionUnitFrameFieldEntry action_score_40721b;
  ActionUnitFrameClassCodeEntry unit_class_code_43e515;
  ActionUnitFrameBitsEntry set_bits_442718;
  ActionUnitFrameFastcallVoidEntry increment_record_frame_406730;
  ActionUnitFrameDeadlineEntry set_deadline_403340;
  ActionUnitFrameVoidEntry wait_42c4e0;
  ActionUnitFrameVoidEntry retain_frame_41e5db;
  ActionUnitFrameVoidEntry release_frame_41e5f6;
  ActionUnitFrameLookupEntry lookup_container_47fa40;
  ActionUnitFrameCaptureEntry capture_surface_4519e6;
  ActionUnitFrameBitmapEntry draw_map_bitmap_451913;
  ActionUnitFrameTileEntry draw_tile_4036f9;
  ActionUnitFrameMapUnitEntry draw_map_unit_43eb1f;
  ActionUnitFrameRenderEntry render_image_45137c;
  ActionUnitFrameSoundEntry play_sound_47467a;
  ActionUnitFrameCopyEntry copy_47fcfd;
  ActionUnitFrameTintEntry tint_4303c0;
  ActionUnitFrameAdjustEntry adjust_43053e;
  ActionUnitFrameSelectionEntry select_unit_435829;
  ActionUnitFrameLabelEntry draw_label_44faf1;
  ActionUnitFramePreviewEntry update_preview_404186;
};

ActionUnitFrameAnimationDependencies&
action_unit_frame_animation_dependencies() noexcept;
void reset_action_unit_frame_animation_dependencies() noexcept;

// Native function 0x004044E9. Run the fixed twenty-seven-frame combat/action
// sequence: capture both 64-pixel sprites, dispatch the nine native frame
// branches, expand six deferred death frames, render target overlays and
// labels, then wait one timing unit and pump the message loop for every frame.
void __fastcall animate_action_unit_frames_4044e9(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
