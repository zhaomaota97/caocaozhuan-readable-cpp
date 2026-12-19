#include <caocao/native/window_placement.hpp>

#include <cstdint>
#include <cstring>
#include <limits>

namespace caocao::native {

std::int32_t mul_div(std::int32_t number, std::int32_t numerator,
                     std::int32_t denominator) noexcept {
  if (denominator <= 0) return -1;
  const auto product = static_cast<std::int64_t>(number) * numerator;
  std::int64_t quotient = 0;
  if (product >= 0) {
    quotient = (product + denominator / 2) / denominator;
  } else {
    quotient = (product - denominator / 2) / denominator;
  }
  if (quotient < std::numeric_limits<std::int32_t>::min() ||
      quotient > std::numeric_limits<std::int32_t>::max()) {
    return -1;
  }
  return static_cast<std::int32_t>(quotient);
}

void place_floating_window(FloatingWindowHost& host, void* object) noexcept {
  host.update_char_bold();
  host.prepare_window(object);

  Point32 origin{};
  (void)host.cursor_position(origin);

  const auto* const object_bytes = static_cast<const std::uint8_t*>(object);
  std::uint32_t window = 0;
  std::memcpy(&window, object_bytes + 4, sizeof(window));

  Rect32 rectangle{};
  (void)host.window_rectangle(window, rectangle);

  const auto screen_width =
      host.system_metric(FloatingWindowHost::kSystemMetricScreenWidth);
  const auto window_width = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle.right) -
      static_cast<std::uint32_t>(rectangle.left));
  if (screen_width / 2 < origin.x) {
    origin.x = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(origin.x) -
        static_cast<std::uint32_t>(window_width));
  }

  const auto screen_height =
      host.system_metric(FloatingWindowHost::kSystemMetricScreenHeight);
  const auto window_height = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle.bottom) -
      static_cast<std::uint32_t>(rectangle.top));
  origin.y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin.y) -
      static_cast<std::uint32_t>(host.multiply_divide(
          origin.y, window_height, screen_height)));

  const auto screen_height_for_bounds =
      host.system_metric(FloatingWindowHost::kSystemMetricScreenHeight);
  const auto maximum_y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(screen_height_for_bounds) -
      static_cast<std::uint32_t>(window_height));
  if (origin.y < 0) {
    origin.y = 0;
  } else if (origin.y > maximum_y) {
    origin.y = maximum_y;
  }

  (void)host.set_window_position(window, origin.x, origin.y, 0, 0,
                                 FloatingWindowHost::kSetWindowPosFlags);
}

void prepare_floating_window(FloatingWindowPreparationHost& host,
                             void* object) noexcept {
  auto* const object_bytes = static_cast<std::uint8_t*>(object);
  std::uint32_t window = 0;
  std::memcpy(&window, object_bytes + 4, sizeof(window));

  const auto parent = host.parent_window(window);
  host.enable_window(parent, 1);
  if (parent != 0) {
    std::memcpy(&window, object_bytes + 4, sizeof(window));
    host.attach_embedded_window(object_bytes + 0xC, window, parent);
  }

  const auto cursor =
      host.load_cursor(0, FloatingWindowPreparationHost::kArrowCursorResource);
  host.set_cursor(cursor);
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
