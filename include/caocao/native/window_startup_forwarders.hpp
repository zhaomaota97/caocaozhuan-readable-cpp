#pragma once

#include <cstdint>

namespace caocao::native {

using StartupPlaySoundResetEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using StartupCopyIndexedEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t index,
    const void* source, std::uint32_t count) noexcept;
using StartupCaptureSurfaceEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using StartupResetDistanceEntry = void(__fastcall*)(void*, void*) noexcept;

struct WindowStartupForwarderDependencies {
  StartupPlaySoundResetEntry play_sound_reset;
  StartupCopyIndexedEntry copy_indexed;
  StartupCaptureSurfaceEntry capture_surface;
  StartupResetDistanceEntry reset_distance;
};

WindowStartupForwarderDependencies&
window_startup_forwarder_dependencies() noexcept;
void reset_window_startup_forwarder_dependencies() noexcept;

// Native function 0x00403147. Read the unit byte at +0x2C, add 100, and
// restart the fixed sound state.
void __fastcall restart_unit_sound_403147(void* unit) noexcept;

// Native functions 0x0044F840 and 0x0044F880. Forward one stack dword into
// indexed fields five and six respectively.
void __fastcall copy_indexed_mode5_44f840(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
void __fastcall copy_indexed_mode6_44f880(
    void* object, void* unused_edx, std::uint32_t value) noexcept;

// Native function 0x004519E6. Forward five arguments to the verified surface
// capture routine.
void __cdecl capture_surface_forward_4519e6(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;

// Native function 0x0045F85F. Reset the fixed 0x004B5F80 window object.
void __cdecl reset_fixed_window_object_45f85f() noexcept;

// Native function 0x0045F850. Reset the fixed window object and then register
// the fixed exit callback 0x0045F880.
void __cdecl reset_window_object_and_register_exit_45f850() noexcept;

}  // namespace caocao::native
