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
  StartupTransitionByteEntry read_second_byte_44f9a0;
  StartupTransitionByteEntry read_first_byte_40b8b0;
  StartupTransitionValueEntry initialize_menu_42b81b;
  StartupTransitionHolderEntry query_holder_47fa40;
  StartupTransitionBindEntry decode_resource_40bc1a;
  StartupTransitionValueEntry select_surface_47cae3;
  StartupTransitionNoArgEntry reset_window_layout_47b4f7;
  StartupTransitionNoArgEntry retain_frame_41e5db;
  StartupTransitionNoArgEntry refresh_surface_41e68f;
  StartupTransitionTwoValueEntry load_palette_41e050;
  StartupTransitionValueEntry set_surface_mode_47d1ca;
  StartupTransitionNoArgEntry wait_tick_41e5f6;
  StartupTransitionBitmapEntry draw_bitmap_47e09b;
  StartupTransitionNoArgEntry wait_transition_40bba8;
};

StartupTransitionDependencies& startup_transition_dependencies() noexcept;
void reset_startup_transition_dependencies() noexcept;

// Native function 0x0040BBD0. Store the low byte of the first argument in the
// fixed 0x004AC63C object, force the second byte to 0xFF in editor mode, and
// signal transition bit two.
void __cdecl set_startup_mode_40bbd0(
    std::uint32_t first, std::uint32_t second) noexcept;

// Native function 0x0040BC37. Query and refresh the startup display resource,
// palette, bitmap and frame using the fixed menu cache and mode bytes.
void __cdecl refresh_startup_display_40bc37() noexcept;

// Native function 0x0040BDD7. Clear the fixed transition state, refresh the
// startup display, wait for a transition event and return that complete state.
std::uint32_t __cdecl reset_and_wait_startup_display_40bdd7() noexcept;

}  // namespace caocao::native
