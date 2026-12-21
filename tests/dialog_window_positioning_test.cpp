#include "support/dialog_window_positioning_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using dialog_window_positioning_test_support::hex32;

std::int32_t coordinate(
    std::uint32_t outer_first, std::uint32_t outer_second,
    std::uint32_t inner_first, std::uint32_t inner_second) {
  const auto numerator = static_cast<std::int32_t>(
      (outer_first + outer_second) - (inner_second - inner_first));
  return static_cast<std::int32_t>(
      static_cast<std::int64_t>(numerator) / 2);
}

std::string expected_output(
    const dialog_window_positioning_test_support::Vector& vector) {
  auto x = coordinate(vector.parent_left, vector.parent_right,
                      vector.dialog_left, vector.dialog_right);
  auto y = coordinate(vector.parent_top, vector.parent_bottom,
                      vector.dialog_top, vector.dialog_bottom);
  const auto child_bottom = static_cast<std::int32_t>(vector.child_bottom);
  if (y < child_bottom) y = child_bottom;
  const auto events = "get-rect:window=" + hex32(vector.parent_window) +
      ";get-rect:window=" + hex32(vector.window) + ";get-rect:window=" +
      hex32(vector.child_window) + ";set-pos:window=" + hex32(vector.window) +
      ":x=" + hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) +
      ":width=00000000:height=00000000:flags=00000005;";
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main() {
  using namespace dialog_window_positioning_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_window_positioning.tsv");
  if (vectors.size() != 8U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
