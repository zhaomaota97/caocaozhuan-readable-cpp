#pragma once

#include <cstdint>

namespace caocao::native {

struct MapWindowPoint {
  std::int32_t x{0};
  std::int32_t y{0};
};

struct MapWindowRectangle {
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
};

using MapWindowResourceEntry = void(__fastcall*)(void* object,
                                                 void* unused_edx) noexcept;
using MapWindowOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using MapWindowLookupEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using MapWindowDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    std::uint8_t* output) noexcept;
using MapWindowHandleEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using MapWindowClientToScreenEntry = std::int32_t(__stdcall*)(
    void* window, void* point) noexcept;
using MapWindowGetWindowLongEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t index) noexcept;
using MapWindowAdjustRectEntry = std::int32_t(__stdcall*)(
    void* rectangle, std::uint32_t style, std::int32_t menu) noexcept;
using MapWindowMoveWindowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept;
using MapWindowGetRectangleEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using MapWindowGetDeviceContextEntry = void*(__stdcall*)(void* window) noexcept;
using MapWindowGetTextMetricsEntry = std::int32_t(__stdcall*)(
    void* device_context, void* metrics) noexcept;
using MapWindowReleaseDeviceContextEntry = std::int32_t(__stdcall*)(
    void* window, void* device_context) noexcept;

struct MapWindowGeometryDependencies {
  MapWindowResourceEntry construct_resource_4032b0;
  MapWindowResourceEntry destroy_resource_4032d0;
  MapWindowOpenEntry open_map_resource_41fb35;
  MapWindowLookupEntry lookup_texture_container_47fa40;
  MapWindowDecodeEntry decode_map_resource_41fc89;
  MapWindowHandleEntry close_map_resource_4192c5;
  MapWindowClientToScreenEntry client_to_screen;
  MapWindowGetWindowLongEntry get_window_long;
  MapWindowAdjustRectEntry adjust_window_rect;
  MapWindowMoveWindowEntry move_window;
  MapWindowGetRectangleEntry get_client_rectangle;
  MapWindowGetDeviceContextEntry get_device_context;
  MapWindowGetTextMetricsEntry get_text_metrics;
  MapWindowReleaseDeviceContextEntry release_device_context;
};

MapWindowGeometryDependencies& map_window_geometry_dependencies() noexcept;
void reset_map_window_geometry_dependencies() noexcept;

// Native function 0x0044A971. Size and position fixed popup window 0x004B5FD8
// from the camera origin and signed map dimensions, clamp it to the work area,
// apply one text-metric height correction when the client is shorter than one
// eighth of the map height, then decode the state's low-byte SMLMAP.E5 index
// into texture-container 0x004AF478.
void __fastcall initialize_map_window_44a971(
    void* state, void* unused_edx) noexcept;

}  // namespace caocao::native
