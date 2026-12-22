#pragma once

#include <cstdint>

namespace caocao::native {

using MapCameraRegionRenderEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using MapCameraFrameEntry = void(__cdecl*)() noexcept;
using MapCameraRefreshEntry = void(__fastcall*)(void*, void*) noexcept;
using MapCameraMoveEntry = void(__fastcall*)(
    void*, void*, std::int32_t, std::int32_t, std::uint8_t) noexcept;
using MapCameraSizeSendEntry = std::intptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
using MapCameraSizeRefreshEntry = void(__fastcall*)(void*, void*) noexcept;
using MapCameraSizeMoveEntry = void(__fastcall*)(
    void*, void*, std::int32_t, std::int32_t, std::uint8_t) noexcept;
using MapCameraInvalidateEntry = std::int32_t(__stdcall*)(
    void*, const void*, std::int32_t) noexcept;
using MapCameraUpdateEntry = std::int32_t(__stdcall*)(void*) noexcept;
using MapCameraVisibleEntry = std::int32_t(__stdcall*)(void*) noexcept;
using MapCameraSurfaceEntry = void(__cdecl*)(std::int32_t) noexcept;
using MapCameraModeEntry = void(__cdecl*)(std::uint32_t) noexcept;
using MapCameraConfigureEntry = void(__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using MapCameraLookupEntry = std::uint8_t*(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using MapCameraCaptureEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    std::uint8_t*) noexcept;
using MapCameraDrawRectangleEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t) noexcept;
using MapCameraDrawBitmapEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*) noexcept;
using MapCameraBorderEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t) noexcept;
using MapCameraSelectSurfaceEntry = void(__cdecl*)(std::int32_t) noexcept;
using MapCameraSetModeEntry = void(__cdecl*)(std::uint32_t) noexcept;
using MapCameraContainerEntry = void*(__fastcall*)(void*, void*) noexcept;
using MapCameraSetActiveWindowEntry = void*(__stdcall*)(void*) noexcept;
using MapCameraSubtractEntry = std::uint8_t(__cdecl*)(
    std::uint32_t, std::uint32_t) noexcept;
using MapCameraSubregionEntry = void(__fastcall*)(
    void*, void*, std::uint8_t, std::uint8_t, std::uint8_t,
    std::uint8_t) noexcept;
using MapCameraPaneBordersEntry = void(__cdecl*)(
    void*, const std::int32_t*) noexcept;
using MapCameraDimensionsEntry = std::uint8_t*(__fastcall*)(
    const void*, void*) noexcept;
using MapCameraOriginStoreEntry = void(__cdecl*)(
    void*, std::uint32_t) noexcept;
using MapCameraCaptureReleaseEntry = std::int32_t(__stdcall*)() noexcept;

struct MapCameraRegionDependencies {
  MapCameraRegionRenderEntry render_region_45218f;
  MapCameraFrameEntry retain_frame_41e5db;
  MapCameraFrameEntry release_frame_41e5f6;
};

struct MapCameraMoveDependencies {
  MapCameraVisibleEntry is_window_visible;
  MapCameraRefreshEntry refresh_region_453b13;
  MapCameraRefreshEntry refresh_viewport_44a6db;
  MapCameraFrameEntry retain_frame_41e5db;
  MapCameraFrameEntry release_frame_41e5f6;
};

struct MapCameraSizeDependencies {
  MapCameraSizeSendEntry send_message;
  MapCameraSizeRefreshEntry refresh_state_453e32;
  MapCameraSizeMoveEntry move_camera_454b7e;
  MapCameraInvalidateEntry invalidate_rect;
  MapCameraUpdateEntry update_window;
};

struct MapCameraBorderDependencies {
  MapCameraVisibleEntry is_window_visible;
  MapCameraFrameEntry retain_frame_41e5db;
  MapCameraFrameEntry release_frame_41e5f6;
  MapCameraConfigureEntry configure_surface_47d1f1;
  MapCameraLookupEntry lookup_container_47fa40;
  MapCameraCaptureEntry capture_bitmap_47e251;
  MapCameraDrawRectangleEntry draw_rectangle_47dbc3;
  MapCameraDrawBitmapEntry draw_bitmap_47e09b;
};

struct MapCameraViewportDependencies {
  MapCameraSelectSurfaceEntry select_surface_47cae3;
  MapCameraSetModeEntry set_surface_mode_47d1ca;
  MapCameraBorderEntry draw_border_4611fa;
};

struct MapCameraReachableAreaDependencies {
  MapCameraSelectSurfaceEntry select_surface_47cae3;
  MapCameraSetModeEntry set_surface_mode_47d1ca;
  MapCameraConfigureEntry configure_surface_47d1f1;
  MapCameraDrawRectangleEntry draw_rectangle_47dbc3;
};

struct MapCameraInitializationDependencies {
  MapCameraSelectSurfaceEntry select_surface_47cae3;
  MapCameraSetModeEntry set_surface_mode_47d1ca;
  MapCameraConfigureEntry configure_surface_47d1f1;
  MapCameraFrameEntry retain_frame_41e5db;
  MapCameraContainerEntry lookup_container_40e090;
  MapCameraDrawBitmapEntry draw_bitmap_47e09b;
  MapCameraRefreshEntry draw_reachable_44a436;
  MapCameraRefreshEntry refresh_viewport_44a6db;
  MapCameraFrameEntry release_frame_41e5f6;
  MapCameraSetActiveWindowEntry set_active_window;
};

struct MapCameraCursorDependencies {
  MapCameraSubtractEntry subtract_47fad0;
  MapCameraSubregionEntry refresh_subregion_453b48;
};

struct MapCameraDragFinishDependencies {
  MapCameraRefreshEntry prepare_origin_motion_45461c;
  MapCameraPaneBordersEntry set_pane_borders_44a842;
  MapCameraDimensionsEntry map_dimensions_461c70;
  MapCameraOriginStoreEntry store_origin_x_455db9;
  MapCameraOriginStoreEntry store_origin_y_455de0;
  MapCameraRefreshEntry reset_object_460d59;
  MapCameraCaptureReleaseEntry release_capture;
  MapCameraSelectSurfaceEntry select_surface_47cae3;
};

MapCameraRegionDependencies& map_camera_region_dependencies() noexcept;
void reset_map_camera_region_dependencies() noexcept;
MapCameraMoveDependencies& map_camera_move_dependencies() noexcept;
void reset_map_camera_move_dependencies() noexcept;
MapCameraSizeDependencies& map_camera_size_dependencies() noexcept;
void reset_map_camera_size_dependencies() noexcept;
MapCameraBorderDependencies& map_camera_border_dependencies() noexcept;
void reset_map_camera_border_dependencies() noexcept;
MapCameraViewportDependencies& map_camera_viewport_dependencies() noexcept;
void reset_map_camera_viewport_dependencies() noexcept;
MapCameraReachableAreaDependencies&
map_camera_reachable_area_dependencies() noexcept;
void reset_map_camera_reachable_area_dependencies() noexcept;
MapCameraInitializationDependencies&
map_camera_initialization_dependencies() noexcept;
void reset_map_camera_initialization_dependencies() noexcept;
MapCameraCursorDependencies& map_camera_cursor_dependencies() noexcept;
void reset_map_camera_cursor_dependencies() noexcept;
MapCameraDragFinishDependencies&
map_camera_drag_finish_dependencies() noexcept;
void reset_map_camera_drag_finish_dependencies() noexcept;

// Native function 0x00453B13. Refresh the complete map region from the signed
// pixel origin stored at object offsets 0x14 and 0x18, truncating each divided
// grid dimension toward zero before narrowing it to the native byte arguments.
void __fastcall refresh_map_region_453b13(void* object, void* unused_edx) noexcept;

// Native function 0x00453B48. Refresh a byte-sized map region beginning at the
// supplied grid origin through the shared 0x0045218F renderer.
void __fastcall refresh_map_subregion_453b48(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept;

// Native function 0x004544D3. Convert a two-byte viewport cell request into
// camera-relative grid coordinates, reject coordinates outside the viewport,
// store the accepted tile at object bytes +0x54/+0x55, then refresh a 1x1, 3x3
// or 5x5 neighbourhood selected by byte +0x61 with saturating inset subtraction.
void __fastcall resolve_map_cursor_4544d3(
    void* object, void* unused_edx, const std::uint8_t* position) noexcept;

// Native function 0x00453E32. When the state flag at offset 0x50 is nonzero,
// clear it and refresh the four byte-sized map extents at offsets 0x44..0x47
// between the matching render-frame retain/release pair.
void __fastcall refresh_map_state_453e32(void* object, void* unused_edx) noexcept;

// Native function 0x0044A6DB. Erase the previous viewport border, recompute the
// visible six-by-six cell rectangle from the current map origin, and redraw it.
void __fastcall refresh_map_viewport_44a6db(void* state, void* unused_edx) noexcept;

// Native function 0x0044A436. Select surface three in mode seven, scan all
// 0x73 unit records, and draw the reachable-area rectangle for every configured
// unit. Group zero uses color 0x2A, group one uses 0xAD, and every other
// reachable group uses 0xAC. Group zero units carrying both mask bits two and
// four receive the inner color-0x2E rectangle before surface zero is restored.
void __fastcall draw_map_reachable_area_44a436(
    void* state, void* unused_edx) noexcept;

// Native function 0x0044A88A. Read the signed map width and height, select
// surface three in mode seven, draw the complete map bitmap from the fixed
// container, render reachable-area rectangles, clear the saved-viewport flag,
// refresh the viewport, release the frame, restore surface zero and activate
// the main game window.
void __fastcall initialize_map_render_44a88a(
    void* state, void* unused_edx) noexcept;

// Native function 0x004611FA. Capture or restore the four one-pixel edges of a
// map viewport rectangle, then draw mode-one rectangle edges on the visible path.
void __cdecl draw_map_viewport_border_4611fa(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t restore) noexcept;

// Native function 0x00461157. Finish an active map drag by preparing camera
// motion, applying its rectangle as pane borders, deriving both six-pixel
// origins from the packed map dimensions, resetting the object, releasing
// capture and restoring surface zero. Inactive drags only restore surface zero.
void __fastcall finish_map_drag_461157(void* object, void* unused_edx) noexcept;

// Native function 0x00454B7E. Clamp and move the map camera by whole cells when
// the byte mode is one, retaining the exact signed divide, wrap and byte-narrow
// behavior, then refresh the map or visible viewport only when required.
void __fastcall move_map_camera_454b7e(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept;

// Native function 0x0047BF83. Forward message five to the sizing window and,
// when the map object is present, refresh its state, apply the native 16-bit
// width/height clamping path, move the camera and repaint the supplied window.
void __cdecl handle_window_size_message_47bf83(
    void* window, std::uintptr_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
