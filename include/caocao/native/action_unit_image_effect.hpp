#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitImageResetEntry = void(__fastcall*)(
    void* resource, void* unused_edx);
using ActionUnitImageOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path);
using ActionUnitImageDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output);
using ActionUnitImageCloseEntry = std::uint32_t(__fastcall*)(void*);
using ActionUnitImageLookupEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count);
using ActionUnitImageIconEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t unit_class);
using ActionUnitImageCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx);
using ActionUnitImageOriginEntry = std::uint64_t(__cdecl*)(
    std::uint16_t coordinates);
using ActionUnitImageRelativeEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinates);
using ActionUnitImageCopyPrefixEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source);
using ActionUnitImageRefreshEntry = void(__fastcall*)(
    void* record, void* unused_edx);
using ActionUnitImageFrameEntry = void(__cdecl*)();
using ActionUnitImageDrawTileEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y);
using ActionUnitImageRenderEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_class,
    const std::uint8_t* pixels);
using ActionUnitImageCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap);
using ActionUnitImageBlendEntry = void(__cdecl*)(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor);
using ActionUnitImageDrawOffsetEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state);
using ActionUnitImageDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount);
using ActionUnitImageWaitEntry = void(__cdecl*)();
using ActionUnitImageSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart);
using ActionUnitImageLoadResourceEntry = std::uint32_t(__cdecl*)(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit);
using ActionUnitImageAddRecordEntry = std::uint8_t(__fastcall*)(
    void* scene, void* unused_edx, std::uint32_t unit_index);
using ActionUnitImagePresentEntry = void(__fastcall*)(
    void* scene, void* unused_edx, std::uint32_t render_context,
    std::uint32_t finalize_presentation);
using ActionUnitImageDestroyEntry = void(__fastcall*)(
    void* scene, void* unused_edx);

struct ActionUnitImageEffectDependencies {
  ActionUnitImageResetEntry reset_resource;
  ActionUnitImageOpenEntry open_resource;
  ActionUnitImageDecodeEntry decode_resource;
  ActionUnitImageCloseEntry close_resource;
  ActionUnitImageLookupEntry lookup_container;
  ActionUnitImageIconEntry action_icon;
  ActionUnitImageCoordinatesEntry record_coordinates;
  ActionUnitImageOriginEntry tile_origin;
  ActionUnitImageRelativeEntry camera_relative_tile;
  ActionUnitImageCopyPrefixEntry copy_record_prefix;
  ActionUnitImageRefreshEntry refresh_action_map;
  ActionUnitImageFrameEntry retain_frame;
  ActionUnitImageDrawTileEntry draw_tile;
  ActionUnitImageRenderEntry render_image;
  ActionUnitImageCaptureEntry capture_surface;
  ActionUnitImageBlendEntry blend;
  ActionUnitImageDrawOffsetEntry draw_offset;
  ActionUnitImageFrameEntry release_frame;
  ActionUnitImageDeadlineEntry set_deadline;
  ActionUnitImageWaitEntry wait;
  ActionUnitImageSoundEntry play_sound;
  ActionUnitImageLoadResourceEntry load_resource;
  ActionUnitImageAddRecordEntry add_record;
  ActionUnitImagePresentEntry present_scene;
  ActionUnitImageDestroyEntry destroy_scene;
};

ActionUnitImageEffectDependencies&
action_unit_image_effect_dependencies() noexcept;
void reset_action_unit_image_effect_dependencies() noexcept;

// Decode the selected action image and item mask, draw the unit and mask at the
// first record's tile and camera-relative position, blink it through the native
// five/ten-tick waits, then capture and palette-blend sixteen 0x20-by-0x20
// frames over the second record's tile. A non-0xFF effect code loads that
// MEFF.E5 entry, appends the object byte at +3 once, presents and destroys the
// temporary scene. The final action-image marker is stored at object +0x1C.
void __fastcall show_action_unit_image_effect(
    void* object, void* unused_edx, char effect) noexcept;

}  // namespace caocao::native
