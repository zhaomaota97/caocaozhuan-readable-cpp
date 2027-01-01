#include "support/dialog_drag_actions_fixture.hpp"
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using dialog_drag_actions_test_support::hex32;

std::string expected_output(
    const dialog_drag_actions_test_support::Vector& vector) {
  std::string events;
  std::uint32_t cursor = vector.saved_cursor;
  std::uint32_t origin_x = vector.origin_x;
  std::uint32_t origin_y = vector.origin_y;
  const auto window = hex32(vector.window);

  if (vector.message == 0x0200U) {
    events = "get-capture:result=" + hex32(vector.capture) + ";";
    if (vector.capture == vector.window) {
      const auto x = static_cast<std::int16_t>(vector.lparam & 0xffffU);
      const auto y = static_cast<std::int16_t>(
          (vector.lparam >> 16U) & 0xffffU);
      events += "client-to-screen:window=" + window + ":point=" +
          hex32(static_cast<std::uint32_t>(x)) + "," +
          hex32(static_cast<std::uint32_t>(y)) + ";set-window-pos:window=" +
          window + ":after=00000000:x=" +
          hex32(static_cast<std::uint32_t>(x - vector.origin_x)) + ":y=" +
          hex32(static_cast<std::uint32_t>(y - vector.origin_y)) +
          ":width=00000000:height=00000000:flags=00000005;";
    }
  } else if (vector.message == 0x0020U) {
    if (((vector.lparam >> 16U) & 0xffffU) == 0x0205U) {
      events = "send-message:window=" + window +
          ":message=00000111:wparam=00000002:lparam=00000000;";
    }
  } else if (vector.message == 0x0201U) {
    cursor = 0xcf000001U;
    origin_x = vector.lparam & 0xffffU;
    origin_y = (vector.lparam >> 16U) & 0xffffU;
    events = "set-capture:window=" + window + ";load-cursor:instance="
        "00000000:resource=00007f86;set-cursor:cursor=7f860001;";
  } else if (vector.message == 0x0202U) {
    events = "get-capture:result=" + hex32(vector.capture) + ";";
    if (vector.capture == vector.window) {
      events += "set-cursor:cursor=" + hex32(vector.saved_cursor) +
          ";release-capture;";
    }
  }

  return "name=" + vector.name + " result=00000000 state=cursor=" +
      hex32(cursor) + ":origin-x=" + hex32(origin_x) + ":origin-y=" +
      hex32(origin_y) + " events=" + events;
}

}  // namespace

int main() {
  using namespace dialog_drag_actions_test_support;
  caocao::native::set_native_image_mapped(true);
  const bool mapped_state_matches =
      &caocao::native::dialog_drag_saved_cursor() ==
          reinterpret_cast<void**>(0x004B68C0U) &&
      &caocao::native::dialog_drag_origin_x() ==
          reinterpret_cast<std::uint32_t*>(0x004B68F0U) &&
      &caocao::native::dialog_drag_origin_y() ==
          reinterpret_cast<std::uint32_t*>(0x004B68F4U);
  caocao::native::set_native_image_mapped(false);
  if (!mapped_state_matches) return 9;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_drag_actions.tsv");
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
