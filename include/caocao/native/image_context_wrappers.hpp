#pragma once

#include <cstdint>

namespace caocao::native {

using ImageContextObjectEntry = std::uintptr_t(__fastcall*)(
    void* holder, void* unused_edx) noexcept;

struct ImageContextWrapperDependencies {
  ImageContextObjectEntry delete_palette_object;
  ImageContextObjectEntry destroy_image_list;
};

ImageContextWrapperDependencies&
image_context_wrapper_dependencies() noexcept;
void reset_image_context_wrapper_dependencies() noexcept;

// Native function 0x0040B5B3. Invoke the palette-object cleanup function with
// the game-owned holder at 0x00492E08 and preserve its return value.
std::uintptr_t __cdecl cleanup_palette_context_40b5b3() noexcept;

// Native functions 0x0040B5FF, 0x0040B64B, 0x0040B697, 0x0040B6E3 and
// 0x0040B72F. Destroy the game-owned image-list holders at the fixed native
// addresses while preserving the callee's return value.
std::uintptr_t __cdecl destroy_image_list_00492e0c_40b5ff() noexcept;
std::uintptr_t __cdecl destroy_image_list_00492e10_40b64b() noexcept;
std::uintptr_t __cdecl destroy_image_list_00492e18_40b697() noexcept;
std::uintptr_t __cdecl destroy_image_list_00492e14_40b6e3() noexcept;
std::uintptr_t __cdecl destroy_image_list_00492e1c_40b72f() noexcept;

}  // namespace caocao::native
