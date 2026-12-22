#pragma once

#include <cstdint>

namespace caocao::native {

using ActionFormTileOriginEntry = std::uint64_t(__cdecl*)(
    std::uint32_t coordinates) noexcept;
using ActionFormRelativeTileEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinates) noexcept;
using ActionFormIconEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t unit_class) noexcept;
using ActionFormResourceResetEntry = void(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ActionFormResourceDestroyEntry = std::uint32_t(__fastcall*)(
    void* resource) noexcept;
using ActionFormRefreshEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionFormRefreshActionEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionFormDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using ActionFormWaitEntry = void(__cdecl*)() noexcept;
using ActionFormResourceOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using ActionFormContainerEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionFormResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using ActionFormResourceCloseEntry = std::uint32_t(__fastcall*)(
    void* resource) noexcept;
using ActionFormSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using ActionFormFrameEntry = void(__cdecl*)() noexcept;
using ActionFormDrawStateEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;
using ActionFormRenderEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_class,
    const std::uint8_t* pixels) noexcept;
using ActionFormCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t bytes) noexcept;
using ActionFormBitsEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t bits) noexcept;
using ActionFormTintEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t tint) noexcept;
using ActionFormCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using ActionFormBlendEntry = void(__cdecl*)(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept;

struct ActionFormAnimationDependencies {
  ActionFormTileOriginEntry tile_origin;
  ActionFormRelativeTileEntry camera_relative_tile;
  ActionFormIconEntry action_icon_action_attack_image_preview_dependencies;
  ActionFormResourceResetEntry reset_resource;
  ActionFormRefreshEntry refresh_map_reset_action_state;
  ActionFormRefreshActionEntry refresh_action_map;
  ActionFormDeadlineEntry set_deadline;
  ActionFormWaitEntry wait_animate_action_unit_frames;
  ActionFormRefreshEntry refresh_forwarded_map;
  ActionFormResourceOpenEntry open_resource;
  ActionFormContainerEntry lookup_container_render_map_region;
  ActionFormResourceDecodeEntry decode_resource_initialize_status_record_slot;
  ActionFormResourceCloseEntry close_resource;
  ActionFormSoundEntry play_sound;
  ActionFormFrameEntry retain_frame;
  ActionFormDrawStateEntry draw_tile;
  ActionFormRenderEntry render_image;
  ActionFormFrameEntry release_frame;
  ActionFormCopyEntry copy_preview_action_special_image;
  ActionFormBitsEntry set_object_bits;
  ActionFormBitsEntry clear_object_bits;
  ActionFormTintEntry add_tint;
  ActionFormCaptureEntry capture_surface_action_form_animation_dependencies;
  ActionFormBlendEntry blend;
  ActionFormResourceDestroyEntry destroy_resource;
};

ActionFormAnimationDependencies& action_form_animation_dependencies() noexcept;
void reset_action_form_animation_dependencies() noexcept;

// Native function 0x004419B6. Resolve the action record's absolute and
// camera-relative tile origin, then run the native two-frame, twelve-frame
// shrink, or thirty-two-frame tint/blend animation before destroying the local
// resource holder.
void __fastcall animate_action_form(
    void* receiver, void* unused_edx, std::uint8_t mode) noexcept;

}  // namespace caocao::native
