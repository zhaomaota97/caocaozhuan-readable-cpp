#include <settings_window_position_fixture.hpp>

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using settings_window_position_test_support::hex32;
using settings_window_position_test_support::Vector;

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(std::int32_t left, std::int32_t right) {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::string expected_events(const Vector& vector) {
  const auto half_width = static_cast<std::int32_t>(
      static_cast<std::int64_t>(
          static_cast<std::int32_t>(vector.screen_width)) / 2);
  auto x = static_cast<std::int32_t>(vector.desired_x);
  if (x < half_width) {
    x = wrapping_add(x, 0x40);
  } else {
    x = wrapping_subtract(
        x, wrapping_subtract(
               wrapping_add(static_cast<std::int32_t>(vector.right), 0x10),
               static_cast<std::int32_t>(vector.left)));
  }

  const auto height = wrapping_subtract(
      static_cast<std::int32_t>(vector.bottom),
      static_cast<std::int32_t>(vector.top));
  const auto height_adjustment = static_cast<std::int32_t>(
      static_cast<std::int64_t>(wrapping_subtract(height, 0x30)) / 2);
  auto y = wrapping_subtract(
      static_cast<std::int32_t>(vector.desired_y), height_adjustment);
  std::string events = "get-rect:window=" + hex32(vector.window) + ';';
  if (static_cast<std::int32_t>(vector.screen_height) <
      wrapping_add(y, height)) {
    y = wrapping_subtract(
        static_cast<std::int32_t>(vector.screen_height), height);
  }
  if (y < 0) y = 0;
  events += "get-parent:window=" + hex32(vector.window) + ';';
  events += "client-to-screen:window=" + hex32(vector.parent) + ":x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ';';
  events += "set-pos:window=" + hex32(vector.window) + ":x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) +
      ":width=00000000:height=00000000:flags=0000000d;";
  return events;
}

}  // namespace

int main() {
  using namespace settings_window_position_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_window_position.tsv");
  if (vectors.size() != 9U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_events(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual.rfind(expected, 0) == 0) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n'
              << "expected prefix: " << expected << '\n'
              << "actual:          " << actual << '\n';
    return 2;
  }
  return 0;
}
