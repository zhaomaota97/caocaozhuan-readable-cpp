#pragma once

#include <cstdint>

namespace caocao::native {

struct Point32 {
  std::int32_t x{0};
  std::int32_t y{0};

  friend constexpr bool operator==(const Point32&,
                                   const Point32&) noexcept = default;
};

struct Size32 {
  std::int32_t width{0};
  std::int32_t height{0};
};

// Mirrors Win32 MulDiv for valid positive denominators.
[[nodiscard]] std::int32_t mul_div(std::int32_t number,
                                   std::int32_t numerator,
                                   std::int32_t denominator) noexcept;

struct FloatingWindowPlacementRequest {
  Point32 cursor;
  Size32 screen;
  Size32 window;
};

// Translation of native Ekd5.exe function 0x0046F9BA. The returned point is
// the top-left corner in physical desktop coordinates.
[[nodiscard]] Point32 place_floating_window(
    const FloatingWindowPlacementRequest& request) noexcept;

// Mirrors MFC CPane::SetBorders at native 0x0044A842. The destination write
// order is left, right, top, bottom at offsets 0x50C, 0x514, 0x510 and 0x518.
void set_pane_borders_44a842(void* object,
                             const std::int32_t* rectangle) noexcept;

}  // namespace caocao::native
