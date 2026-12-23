#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

constexpr std::size_t kStatusMarkerCapacity = 0xFAU;
constexpr std::size_t kStatusEffectTileBytes = 0x900U;
constexpr std::size_t kStatusEffectTileCount = 9U;

struct StatusMarkerRecord {
  std::uint8_t x;
  std::uint8_t y;
  std::uint8_t marker;
  std::uint8_t original;
  std::uint8_t flag;
};

static_assert(sizeof(StatusMarkerRecord) == 5U);

struct StatusMarkerView {
  StatusMarkerRecord* records;
  std::uint8_t* object_cells;
  std::uint8_t* marker_cells;
  std::uint8_t* terrain_cells;
  std::uint8_t* effect_tiles;
  std::uint32_t width;
  std::uint32_t height;
};

using StatusMarkerViewEntry = StatusMarkerView (__cdecl*)() noexcept;
using StatusMarkerOriginEntry = void (__fastcall*)(
    void* camera, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using StatusMarkerCameraOffsetEntry = std::uint32_t (__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using StatusMarkerSoundEntry = void (__fastcall*)(
    void* sound_state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using StatusMarkerDeadlineEntry = void (__cdecl*)(std::uint32_t amount) noexcept;
using StatusMarkerWaitEntry = void (__cdecl*)() noexcept;
using StatusMarkerRefreshEntry = void (__fastcall*)(
    void* camera, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept;
using StatusMarkerClearResourceEntry = void* (__cdecl*)(void* resource) noexcept;
using StatusMarkerOpenResourceEntry = bool (__cdecl*)(
    void* resource, const char* path) noexcept;
using StatusMarkerDecompressEntry = std::uint32_t (__cdecl*)(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept;
using StatusMarkerCloseResourceEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* resource) noexcept;
using StatusMarkerDestroyResourceEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* resource, void* unused_edx) noexcept;
using StatusMarkerInputWordEntry = std::uint16_t (__cdecl*)() noexcept;

struct StatusMarkerDependencies {
  StatusMarkerViewEntry view;
  void* camera;
  StatusMarkerOriginEntry set_origin;
  StatusMarkerCameraOffsetEntry camera_x;
  StatusMarkerCameraOffsetEntry camera_y;
  void* resource;
  void* sound_state;
  StatusMarkerClearResourceEntry clear_resource;
  StatusMarkerOpenResourceEntry open_resource;
  StatusMarkerDecompressEntry decompress_resource;
  StatusMarkerCloseResourceEntry close_resource;
  StatusMarkerDestroyResourceEntry destroy_resource;
  StatusMarkerSoundEntry play_sound;
  StatusMarkerDeadlineEntry set_deadline;
  StatusMarkerWaitEntry wait;
  StatusMarkerRefreshEntry refresh;
  StatusMarkerInputWordEntry read_input_word;
};

StatusMarkerDependencies& status_marker_dependencies() noexcept;
void reset_status_marker_dependencies() noexcept;
void reset_status_marker_records() noexcept;

// Place a status marker at the requested cell and preserve the previous map
// byte in the native five-byte status-marker record. Flags zero and one/two
// select marker bytes 0x1A and 0x1B; other flags retain the caller marker.
// Flags below four use the marker layer and a one-cell refresh, while higher
// flags decode the GATE.E5 nine-tile effect and refresh a 3x3 neighbourhood.
void __stdcall place_status_marker(
    std::uint8_t x, std::uint8_t y, std::uint8_t marker,
    std::uint8_t flag, std::int32_t set_origin,
    std::int32_t skip_effect_side_effects) noexcept;

// Remove the first status record matching x, y and flag, restore the saved map
// byte, clear all five record bytes and refresh the affected layer. Higher
// flags decode GATE.E5 with the native removal index and restore the 3x3 block.
void __stdcall remove_status_marker(
    std::uint8_t x, std::uint8_t y, std::uint8_t flag,
    std::int32_t set_origin) noexcept;

}  // namespace caocao::native
