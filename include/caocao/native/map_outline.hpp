#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct MapOutlineState {
  std::array<std::uint8_t, 0x1B85> prefix{};
  std::uint8_t pattern;
  std::uint8_t x;
  std::uint8_t y;
};

static_assert(offsetof(MapOutlineState, pattern) == 0x1B85);
static_assert(offsetof(MapOutlineState, x) == 0x1B86);
static_assert(offsetof(MapOutlineState, y) == 0x1B87);

// Native function 0x00452898. Mark the original map-outline pattern selected
// by object byte +0x1B85, optionally including the center byte coordinate.
void __fastcall mark_map_outline_452898(
    const MapOutlineState* state, void* unused_edx,
    std::uint32_t include_center) noexcept;

}  // namespace caocao::native
