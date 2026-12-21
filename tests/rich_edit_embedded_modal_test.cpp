#include "support/rich_edit_embedded_modal_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using rich_edit_embedded_modal_test_support::hex32;
using rich_edit_embedded_modal_test_support::wrapping_add;
using rich_edit_embedded_modal_test_support::wrapping_subtract;

std::string expected_output(
    const rich_edit_embedded_modal_test_support::Vector& v) {
  std::string events;
  events += "c:000005cf:" + hex32(v.editor_control) + ";";
  events += "e:" + hex32(v.receiver) + ":" + hex32(v.window) + ":00000110:" +
      hex32(v.editor_control) + ":000005cf:" + hex32(v.nested_result) + ";";
  events += "r:" + hex32(v.receiver) + ":0000000a:" +
      hex32(v.resize_delta) + ";";
  events += "c:00000002:" + hex32(v.action_control) + ";";
  events += "g:a:" + hex32(v.control_left) + "," + hex32(v.control_top) +
      "," + hex32(v.control_right) + "," + hex32(v.control_bottom) + ":" +
      hex32(v.rect_result) + ";";
  const auto screen_x = wrapping_add(v.control_left, v.screen_dx);
  const auto screen_y = wrapping_add(v.control_top, v.screen_dy);
  events += "s:" + hex32(v.window) + ":" + hex32(v.control_left) + "," +
      hex32(v.control_top) + ":" +
      hex32(static_cast<std::uint32_t>(screen_x)) + "," +
      hex32(static_cast<std::uint32_t>(screen_y)) + ":" +
      hex32(v.screen_result) + ";";
  events += "p:a:00000000:" +
      hex32(static_cast<std::uint32_t>(screen_x)) + ":" +
      hex32(static_cast<std::uint32_t>(wrapping_add(
          static_cast<std::uint32_t>(screen_y), v.resize_delta))) +
      ":00000000:00000000:0000000d:" + hex32(v.set_result) + ";";
  events += "g:w:" + hex32(v.window_left) + "," + hex32(v.window_top) +
      "," + hex32(v.window_right) + "," + hex32(v.window_bottom) + ":" +
      hex32(v.rect_result) + ";";
  const auto width = wrapping_subtract(v.window_right, v.window_left);
  const auto height = wrapping_add(
      static_cast<std::uint32_t>(
          wrapping_subtract(v.window_bottom, v.window_top)),
      v.resize_delta);
  events += "p:w:00000000:00000000:00000000:" +
      hex32(static_cast<std::uint32_t>(width)) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":0000000e:" +
      hex32(v.set_result) + ";";
  events += "z:" + hex32(v.window) + ":" + hex32(v.anchor) + ";";
  return "name=" + v.name + " events=" + events;
}

}  // namespace

int main() {
  using namespace rich_edit_embedded_modal_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_embedded_modal.tsv");
  if (vectors.size() != 9U) return 10;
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
