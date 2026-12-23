#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct ViewportCoordinateState {
  std::uint8_t registration_flags = 0U;
  std::array<std::uint8_t, 2> coordinate{0U, 0U};
};

using ViewportIdentityEntry = std::uint32_t(__fastcall*)(void*) noexcept;
using ViewportRegisterExitEntry = std::int32_t(__cdecl*)(
    std::uint32_t) noexcept;
using ViewportEqualEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t*, const std::uint8_t*) noexcept;
using ViewportCopyEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;

struct ViewportCoordinateDependencies {
  ViewportIdentityEntry identity;
  ViewportRegisterExitEntry register_exit;
  ViewportEqualEntry equal;
  ViewportCopyEntry copy;
};

ViewportCoordinateDependencies& viewport_coordinate_dependencies() noexcept;
void reset_viewport_coordinate_dependencies() noexcept;
ViewportCoordinateState& viewport_coordinate_state() noexcept;
void reset_viewport_coordinate_state() noexcept;

// Reject positions at or beyond the object's signed viewport rectangle with
// the cached pair 0xFF,0xFF. Otherwise divide each viewport-relative signed
// coordinate by 0x30 using the original truncating sequence, update the cached
// pair only when the two bytes differ, and return the fixed cache pointer.
std::uint8_t* __fastcall camera_relative_viewport_coordinate(
    const void* object, void*) noexcept;

}  // namespace caocao::native
