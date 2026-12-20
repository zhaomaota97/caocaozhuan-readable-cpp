#pragma once

#include <cstdint>

namespace caocao::native {

using WindowObjectShowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using WindowObjectGlobalEntry = std::uint8_t* (__fastcall*)(
    std::uint32_t address) noexcept;

struct WindowObjectStateDependencies {
  WindowObjectShowEntry show_window;
  WindowObjectGlobalEntry global_object;
  std::uintptr_t main_window_4b5ff0;
};

WindowObjectStateDependencies&
window_object_state_dependencies() noexcept;
void reset_window_object_state_dependencies() noexcept;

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

}  // namespace caocao::native
