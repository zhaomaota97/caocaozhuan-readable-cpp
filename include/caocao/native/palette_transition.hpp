#pragma once

#include <cstdint>

namespace caocao::native {

using PaletteTransitionDeviceDepthEntry = std::uint32_t (__cdecl*)() noexcept;
using PaletteTransitionPumpEntry = void (__cdecl*)() noexcept;
using PaletteTransitionSurfaceModeEntry = void (__cdecl*)(std::uint32_t mode) noexcept;
using PaletteTransitionAnimateEntry = void (__cdecl*)(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept;
using PaletteTransitionDeadlineEntry = void (__cdecl*)(
    std::uint32_t amount) noexcept;
using PaletteTransitionWaitEntry = void (__cdecl*)() noexcept;
using PaletteTransitionFixedContextEntry = void (__cdecl*)() noexcept;

struct PaletteTransitionDependencies {
  PaletteTransitionDeviceDepthEntry get_device_depth;
  PaletteTransitionPumpEntry pump_message;
  PaletteTransitionSurfaceModeEntry set_surface_mode;
  PaletteTransitionAnimateEntry animate_palette;
  PaletteTransitionDeadlineEntry set_deadline;
  PaletteTransitionWaitEntry wait_for_deadline;
  PaletteTransitionFixedContextEntry release_fixed_window_objects_475efa;
  PaletteTransitionFixedContextEntry flush_fixed_window_objects_475f45;
};

PaletteTransitionDependencies& palette_transition_dependencies() noexcept;
void reset_palette_transition_dependencies() noexcept;

// Native function 0x0041E222. Execute the zero-argument palette transition
// wrapper, which animates entries 10..245 to black.
void fade_palette_to_black_41e222() noexcept;

// Native function 0x0041E231. A zero argument animates entries 10..245 to
// black. Any nonzero argument fades the native loaded palette from full
// brightness through zero in eleven integer-scaled steps.
void fade_loaded_palette_41e231(std::int32_t mode) noexcept;

// Native function 0x0041E405. Fade entries 10..245 from black through 90%
// over ten steps, restore the complete palette, wait three ticks and flush the
// fixed window object.
void restore_loaded_palette_41e405() noexcept;

// Native function 0x0041E5C2. Release the fixed native window objects before
// fading the loaded palette through 0041E231(1).
void release_and_fade_loaded_palette_41e5c2() noexcept;
std::uint32_t release_and_fade_and_return_one_413ee2() noexcept;

}  // namespace caocao::native
