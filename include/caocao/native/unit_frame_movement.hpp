#pragma once

#include <cstdint>

namespace caocao::native {

using UnitFrameAnimationTableEntry = std::uint32_t (__fastcall*)(
    std::uint32_t index) noexcept;
using UnitFrameAnimationCaptureEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t index) noexcept;
using UnitFrameAnimationContainerEntry = std::uint32_t (__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using UnitFrameAnimationRecordWidthEntry = std::int32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitFrameAnimationDecodeEntry = void (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    std::uint8_t* output) noexcept;
using UnitFrameAnimationFrameEntry = void (__cdecl*)() noexcept;
using UnitFrameAnimationBlendEntry = void (__cdecl*)(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept;
using UnitFrameAnimationDrawEntry = void (__cdecl*)(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, const void* bitmap) noexcept;
using UnitFrameAnimationDeadlineEntry = void (__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using UnitFrameAnimationWaitEntry = void (__cdecl*)() noexcept;

struct UnitFrameAnimationDependencies {
  UnitFrameAnimationTableEntry table_930;
  UnitFrameAnimationTableEntry table_950;
  UnitFrameAnimationCaptureEntry capture_unit_frame_animation_dependencies;
  UnitFrameAnimationContainerEntry container;
  UnitFrameAnimationRecordWidthEntry record_width;
  UnitFrameAnimationDecodeEntry decode;
  UnitFrameAnimationFrameEntry retain;
  UnitFrameAnimationBlendEntry blend;
  UnitFrameAnimationDrawEntry draw_animate_unit_frame;
  UnitFrameAnimationFrameEntry release_animate_unit_frame;
  UnitFrameAnimationDeadlineEntry deadline_unit_frame_animation_dependencies;
  UnitFrameAnimationWaitEntry wait_animate_action_unit_frames;
};

using UnitFrameMoveDrawEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t index) noexcept;
using UnitFrameMoveAnimateEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t index,
    std::uint32_t prepare, std::uint32_t animate) noexcept;

struct UnitFrameMovementDependencies {
  UnitFrameMoveDrawEntry draw_unit_frame_movement_dependencies;
  UnitFrameMoveDrawEntry capture_unit_frame_animation_dependencies;
  UnitFrameMoveAnimateEntry animate_show_unit_frame;
  UnitFrameAnimationFrameEntry retain;
  UnitFrameAnimationFrameEntry release_animate_unit_frame;
  UnitFrameAnimationDeadlineEntry deadline_unit_frame_animation_dependencies;
  UnitFrameAnimationWaitEntry wait_animate_action_unit_frames;
};

using UnitFramePresencePaletteEntry = void (__cdecl*)(
    std::int32_t first_index, std::int32_t count,
    std::uint8_t* output) noexcept;

struct UnitFramePresenceDependencies {
  UnitFrameAnimationTableEntry table_930;
  UnitFrameAnimationTableEntry table_950;
  UnitFrameAnimationContainerEntry container;
  UnitFrameAnimationBlendEntry blend;
  UnitFrameAnimationDrawEntry draw_animate_unit_frame;
  UnitFrameMoveDrawEntry draw_unit_frame_movement_dependencies;
  UnitFrameMoveAnimateEntry animate_show_unit_frame;
  UnitFrameAnimationFrameEntry retain;
  UnitFrameAnimationFrameEntry release_animate_unit_frame;
  UnitFrameAnimationDeadlineEntry deadline_unit_frame_animation_dependencies;
  UnitFrameAnimationWaitEntry wait_animate_action_unit_frames;
  UnitFramePresencePaletteEntry palette_unit_frame_presence_dependencies;
};

UnitFrameAnimationDependencies& unit_frame_animation_dependencies() noexcept;
void reset_unit_frame_animation_dependencies() noexcept;
UnitFrameMovementDependencies& unit_frame_movement_dependencies() noexcept;
void reset_unit_frame_movement_dependencies() noexcept;
UnitFramePresenceDependencies& unit_frame_presence_dependencies() noexcept;
void reset_unit_frame_presence_dependencies() noexcept;

// Native function 0x00432ED9. Capture and decode the indexed 0x40-by-0x50
// frame, optionally blend fifteen descending mask frames into the scratch
// buffer, then restore the base frame through the verified rendering helpers.
void __fastcall animate_unit_frame(
    void* object, void* unused_edx, std::uint32_t index,
    std::uint32_t prepare, std::uint32_t animate) noexcept;

// Native function 0x00432AF4. Find the first of eight stride-0x0C entries with
// the requested identity, move its signed +4/+8 coordinates toward the target
// with the native quarter-distance velocity, and run the draw, capture, frame
// restore, deadline and message-pump sequence after every coordinate step.
void __fastcall move_unit_frame(
    void* object, void* unused_edx, std::uint32_t identity,
    std::int32_t target_x, std::int32_t target_y) noexcept;

// Native function 0x00433070. Fade a found stride-0x0C entry through ascending
// blend frames zero through fifteen, restore its base frame, and release the
// slot back to identity 0xFFFF.
void __fastcall hide_unit_frame(
    void* object, void* unused_edx, std::uint32_t identity) noexcept;

// Native function 0x004331BE. Claim the 0xFFFF slot, write identity and
// coordinates, sample palette entry 0x3A, then prepare and optionally animate
// the frame according to whether that palette entry is exactly black.
void __fastcall show_unit_frame(
    void* object, void* unused_edx, std::uint32_t identity,
    std::uint32_t x, std::int32_t y) noexcept;

}  // namespace caocao::native
