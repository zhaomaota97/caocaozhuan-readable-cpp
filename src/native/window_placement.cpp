#include <caocao/native/window_placement.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {

std::int32_t mul_div(std::int32_t number, std::int32_t numerator,
                     std::int32_t denominator) noexcept {
  const auto product = static_cast<std::int64_t>(number) * numerator;
  if (product >= 0) {
    return static_cast<std::int32_t>((product + denominator / 2) / denominator);
  }
  return static_cast<std::int32_t>((product - denominator / 2) / denominator);
}

Point32 place_floating_window(
    const FloatingWindowPlacementRequest& request) noexcept {
  Point32 origin = request.cursor;

  // The native routine compares against GetSystemMetrics(SM_CXSCREEN) / 2.
  if (request.screen.width / 2 < request.cursor.x) {
    origin.x -= request.window.width;
  }

  // GetSystemMetrics(SM_CYSCREEN), GetWindowRect and MulDiv are retained as
  // separate integer operations because MulDiv rounds instead of truncating.
  const auto scaled_y =
      mul_div(request.cursor.y, request.window.height, request.screen.height);
  origin.y -= scaled_y;

  const auto maximum_y = request.screen.height - request.window.height;
  if (origin.y < 0) {
    origin.y = 0;
  } else if (maximum_y < origin.y) {
    origin.y = maximum_y;
  }
  return origin;
}

void set_pane_borders_44a842(void* object,
                             const std::int32_t* rectangle) noexcept {
  auto* destination = static_cast<std::uint8_t*>(object);
  std::memcpy(destination + 0x50C, rectangle + 0, sizeof(std::int32_t));
  std::memcpy(destination + 0x514, rectangle + 2, sizeof(std::int32_t));
  std::memcpy(destination + 0x510, rectangle + 1, sizeof(std::int32_t));
  std::memcpy(destination + 0x518, rectangle + 3, sizeof(std::int32_t));
}

}  // namespace caocao::native
