#pragma once

#include <cstdint>

namespace caocao::native {

using WindowObjectShowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using WindowObjectGlobalEntry = std::uint8_t* (__fastcall*)(
    std::uint32_t address) noexcept;
using WindowObjectSelectSurfaceEntry = void (__cdecl*)(
    std::int32_t surface_index) noexcept;
using WindowObjectFillRectangleEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept;
using WindowObjectSetCaptureEntry = void* (__stdcall*)(void* window) noexcept;
using WindowObjectGetCaptureEntry = void* (__stdcall*)() noexcept;
using WindowObjectReleaseCaptureEntry = std::int32_t (__stdcall*)() noexcept;
using WindowObjectDrawBorderEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t restore) noexcept;
using WindowObjectResetDistanceEntry = void (__fastcall*)(void*, void*) noexcept;

struct WindowObjectStateDependencies {
  WindowObjectShowEntry show_window;
  WindowObjectGlobalEntry global_object;
  std::uintptr_t main_window_4b5ff0;
};

struct WindowObjectControlDependencies {
  WindowObjectSelectSurfaceEntry select_surface;
  WindowObjectFillRectangleEntry fill_rectangle;
  WindowObjectSetCaptureEntry set_capture;
  std::int32_t frame_x_486870;
  std::int32_t frame_y_486874;
  std::int32_t frame_width_486878;
  std::int32_t frame_height_48687c;
  WindowObjectDrawBorderEntry draw_border;
  WindowObjectResetDistanceEntry reset_distance;
  WindowObjectGetCaptureEntry get_capture;
  WindowObjectReleaseCaptureEntry release_capture;
};

WindowObjectStateDependencies&
window_object_state_dependencies() noexcept;
void reset_window_object_state_dependencies() noexcept;
WindowObjectControlDependencies&
window_object_control_dependencies() noexcept;
void reset_window_object_control_dependencies() noexcept;

// Native function 0x00460B9E. Hide the fixed main window and mark the object
// only when its dword at +0x08 is still zero.
void __fastcall hide_main_window_if_unmarked_460b9e(void* object, void*) noexcept;

// Native function 0x00460D59. Reset the object's transient coordinates and
// reload both native rectangles, map byte dimensions and six-pixel extents.
void __fastcall reset_window_object_distance_460d59(void* object, void*) noexcept;

// Native function 0x00461C20. Mark the object's dword at +0x04, reset its
// distance fields and return the original object.
void* __fastcall initialize_window_object_distance_461c20(
    void* object, void*) noexcept;

// Native function 0x00460C6C. Select surface nine, fill the fixed frame with
// color 0x12 in mode zero, then restore surface zero.
void __fastcall draw_window_object_frame_460c6c(void* object, void*) noexcept;

// Native function 0x00460CB1. Reset the object and enter capture only when the
// packed low/high point is inside the signed inclusive native rectangle.
void __fastcall capture_window_object_at_point_460cb1(
    void* object, void*, void* window, std::uint32_t packed_point) noexcept;

// Native function 0x00460EC2. While capture is active, translate the packed
// point into clamped minimap border movement and release capture outside the
// canonical rectangle when the captured window matches.
void __fastcall drag_window_object_460ec2(
    void* object, void*, void* window, std::uint32_t packed_point) noexcept;

}  // namespace caocao::native
