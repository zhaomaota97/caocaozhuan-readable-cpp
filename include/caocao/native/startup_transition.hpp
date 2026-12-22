#pragma once

#include <cstdint>

namespace caocao::native {

using StartupTransitionByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using StartupTransitionValueEntry = void(__cdecl*)(std::uint32_t value) noexcept;
using StartupTransitionTwoValueEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using StartupTransitionHolderEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using StartupTransitionBindEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t index,
    std::uint32_t data) noexcept;
using StartupTransitionNoArgEntry = void(__cdecl*)() noexcept;
using StartupTransitionBitmapEntry = void(__cdecl*)(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t bitmap) noexcept;

struct StartupTransitionDependencies {
  StartupTransitionByteEntry read_second_byte;
  StartupTransitionByteEntry read_first_byte;
  StartupTransitionValueEntry initialize_menu;
  StartupTransitionHolderEntry query_holder;
  StartupTransitionBindEntry decode_resource_startup_transition_dependencies;
  StartupTransitionValueEntry select_surface;
  StartupTransitionNoArgEntry reset_window_layout;
  StartupTransitionNoArgEntry retain_frame;
  StartupTransitionNoArgEntry refresh_surface_save_prompt_sequence_dependencies;
  StartupTransitionTwoValueEntry load_palette;
  StartupTransitionValueEntry set_surface_mode;
  StartupTransitionNoArgEntry wait_tick;
  StartupTransitionBitmapEntry draw_bitmap_draw_map_viewport_border;
  StartupTransitionNoArgEntry wait_transition;
};

StartupTransitionDependencies& startup_transition_dependencies() noexcept;
void reset_startup_transition_dependencies() noexcept;

// Native function 0x0040BBD0. Store the low byte of the first argument in the
// fixed 0x004AC63C object, force the second byte to 0xFF in editor mode, and
// signal transition bit two.
void __cdecl set_startup_mode(
    std::uint32_t first, std::uint32_t second) noexcept;

// Native function 0x0040BC37. Query and refresh the startup display resource,
// palette, bitmap and frame using the fixed menu cache and mode bytes.
void __cdecl refresh_startup_display() noexcept;

// Native function 0x0040BDD7. Clear the fixed transition state, refresh the
// startup display, wait for a transition event and return that complete state.
std::uint32_t __cdecl reset_and_wait_startup_display() noexcept;

}  // namespace caocao::native
