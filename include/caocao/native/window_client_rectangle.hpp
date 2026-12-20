#pragma once

#include <cstdint>

namespace caocao::native {

struct NativeClientRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct NativeClientPoint {
  std::int32_t x;
  std::int32_t y;
};

using WindowClientGetParentEntry = void* (__stdcall*)(void* window) noexcept;
using WindowClientPointEntry = std::int32_t (__stdcall*)(
    void* window, NativeClientPoint* point) noexcept;
using WindowClientGetRectangleEntry = std::int32_t (__stdcall*)(
    void* window, NativeClientRectangle* rectangle) noexcept;

struct WindowClientRectangleDependencies {
  WindowClientGetParentEntry get_parent;
  WindowClientPointEntry client_to_screen;
  WindowClientPointEntry screen_to_client;
  WindowClientGetRectangleEntry get_client_rectangle;
};

WindowClientRectangleDependencies&
window_client_rectangle_dependencies() noexcept;
void reset_window_client_rectangle_dependencies() noexcept;

// Native function 0x00461B6A. Resolve the child client rectangle into the
// immediate parent's client coordinates. The return value is the low 32-bit
// product of the four Win32 success results, with the native signed multiply
// wrapping and fixed ClientToScreen/ScreenToClient/GetClientRect order.
std::int32_t __cdecl get_client_rectangle_in_parent_461b6a(
    void* window, NativeClientRectangle* rectangle) noexcept;

}  // namespace caocao::native
