#include <caocao/native/window_placement.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <string>
#include <vector>

using caocao::native::FloatingWindowHost;
using caocao::native::Point32;
using caocao::native::Rect32;

namespace {

struct Object {
  std::uint32_t prefix;
  std::uintptr_t window;
  std::uint32_t tail;
};

struct WindowCall {
  std::uintptr_t window;
  std::int32_t x;
  std::int32_t y;
  std::int32_t width;
  std::int32_t height;
  std::uint32_t flags;
};

class TestHost final : public FloatingWindowHost {
 public:
  TestHost(Point32 cursor_value, Rect32 rectangle_value,
           std::uintptr_t prepared_value,
           std::array<std::int32_t, 2> heights_value,
           std::int32_t width_value = 1920)
      : cursor(cursor_value),
        rectangle(rectangle_value),
        prepared_window(prepared_value),
        heights(heights_value),
        width(width_value) {}

  void update_char_bold() noexcept override { events.emplace_back("bold"); }

  void prepare_window(void* object) noexcept override {
    events.emplace_back("prepare");
    static_cast<Object*>(object)->window = prepared_window;
  }

  bool cursor_position(Point32& point) noexcept override {
    events.emplace_back("cursor");
    point = cursor;
    return true;
  }

  bool window_rectangle(std::uintptr_t window,
                        Rect32& value) noexcept override {
    events.emplace_back("rectangle:" + std::to_string(window));
    value = rectangle;
    return true;
  }

  std::int32_t system_metric(std::uint32_t index) noexcept override {
    if (index == kSystemMetricScreenWidth) {
      events.emplace_back("metric:0");
      return width;
    }
    events.emplace_back("metric:1");
    return heights[height_index++];
  }

  std::int32_t multiply_divide(std::int32_t number, std::int32_t numerator,
                               std::int32_t denominator) noexcept override {
    events.emplace_back("muldiv:" + std::to_string(number) + ":" +
                        std::to_string(numerator) + ":" +
                        std::to_string(denominator));
    return caocao::native::mul_div(number, numerator, denominator);
  }

  bool set_window_position(std::uintptr_t window, std::int32_t x,
                           std::int32_t y, std::int32_t window_width,
                           std::int32_t window_height,
                           std::uint32_t flags) noexcept override {
    events.emplace_back("set");
    placement = {window, x, y, window_width, window_height, flags};
    return true;
  }

  Point32 cursor;
  Rect32 rectangle;
  std::uintptr_t prepared_window;
  std::array<std::int32_t, 2> heights;
  std::int32_t width;
  std::size_t height_index{0};
  std::vector<std::string> events;
  WindowCall placement{};
};

void check(bool value) {
  if (!value) std::exit(1);
}

void test_normal_placement() {
  Object object{0x12345678, 0x11111111, 0xAABBCCDD};
  TestHost host({960, 100}, {-10, -20, 259, 202}, 0x22222222,
                {1080, 1080});
  caocao::native::place_floating_window(host, &object);

  check(object.window == 0x22222222);
  check(host.events == std::vector<std::string>{
                           "bold", "prepare", "cursor",
                           "rectangle:572662306", "metric:0",
                           "metric:1", "muldiv:100:222:1080",
                           "metric:1", "set"});
  check(host.placement.window == 0x22222222);
  check(host.placement.x == 960);
  check(host.placement.y == 79);
  check(host.placement.width == 0);
  check(host.placement.height == 0);
  check(host.placement.flags == 0x0D);
}

void test_right_edge_and_bottom_clamp() {
  Object object{};
  TestHost host({961, 2000}, {0, 0, 269, 222}, 0x33333333,
                {1080, 1000});
  caocao::native::place_floating_window(host, &object);

  check(host.placement.window == 0x33333333);
  check(host.placement.x == 692);
  check(host.placement.y == 778);
}

void test_signed_coordinate_and_muldiv_boundaries() {
  Object object{};
  TestHost host({-1, -3}, {10, 20, 12, 22}, 0x44444444,
                {1080, 1080}, 1001);
  caocao::native::place_floating_window(host, &object);

  check(host.placement.x == -1);
  check(host.placement.y == 0);
  check(caocao::native::mul_div(-3, 2, 3) == -2);
  check(caocao::native::mul_div(3, 2, 3) == 2);
  check(caocao::native::mul_div(1, 1, 0) == -1);
  check(caocao::native::mul_div(
            std::numeric_limits<std::int32_t>::max(),
            std::numeric_limits<std::int32_t>::max(), 1) == -1);
  check(caocao::native::mul_div(
            std::numeric_limits<std::int32_t>::min(),
            std::numeric_limits<std::int32_t>::max(), 1) == -1);
}

}  // namespace

int main() {
  test_normal_placement();
  test_right_edge_and_bottom_clamp();
  test_signed_coordinate_and_muldiv_boundaries();
  return 0;
}
