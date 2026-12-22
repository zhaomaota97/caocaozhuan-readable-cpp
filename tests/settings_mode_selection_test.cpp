#include <settings_mode_selection_fixture.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using settings_mode_selection_test_support::hex32;
using settings_mode_selection_test_support::Vector;

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(std::int32_t left, std::int32_t right) {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

std::string expected_output(const Vector& vector) {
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
  auto y = wrapping_subtract(
      static_cast<std::int32_t>(vector.desired_y),
      static_cast<std::int32_t>(static_cast<std::int64_t>(
          wrapping_subtract(height, 0x30)) / 2));
  if (static_cast<std::int32_t>(vector.screen_height) <
      wrapping_add(y, height)) {
    y = wrapping_subtract(
        static_cast<std::int32_t>(vector.screen_height), height);
  }
  if (y < 0) y = 0;

  std::string events = "get-rect:window=" + hex32(vector.window) +
      ";get-parent:window=" + hex32(vector.window) +
      ";client-to-screen:window=" + hex32(vector.parent) + ":x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) +
      ";set-pos:window=" + hex32(vector.window) + ":x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) +
      ":width=00000000:height=00000000:flags=0000000d;";
  const std::array<std::uint32_t, 4> identifiers = {
      0x507U, 0x508U, 0x509U, 0x50BU};
  const std::array<std::uint32_t, 4> enabled = {
      vector.enable_first, vector.enable_second, vector.enable_third, 1U};
  for (std::size_t index = 0; index < identifiers.size(); ++index) {
    const auto control = 0x51000000U + identifiers[index];
    events += "get-item:dialog=" + hex32(vector.window) + ":id=" +
        hex32(identifiers[index]) + ";enable:window=" + hex32(control) +
        ":enabled=" + hex32(enabled[index]) + ';';
  }

  std::array<std::uint8_t, 0x44> receiver{};
  receiver.fill(0xa5U);
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::memcpy(receiver.data() + 0x24U, &window, sizeof(window));
  std::memcpy(receiver.data() + 0x2cU, &vector.desired_x,
              sizeof(vector.desired_x));
  std::memcpy(receiver.data() + 0x30U, &vector.desired_y,
              sizeof(vector.desired_y));
  std::memcpy(receiver.data() + 0x34U, &vector.enable_first,
              sizeof(vector.enable_first));
  std::memcpy(receiver.data() + 0x38U, &vector.enable_second,
              sizeof(vector.enable_second));
  std::memcpy(receiver.data() + 0x3cU, &vector.enable_third,
              sizeof(vector.enable_third));
  const std::uint32_t forced_fourth = 1U;
  std::memcpy(receiver.data() + 0x40U, &forced_fourth,
              sizeof(forced_fourth));
  return events + "state=" + hex32(fnv1a(receiver.data(), receiver.size()));
}

}  // namespace

int main() {
  using namespace settings_mode_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_mode_selection.tsv");
  if (vectors.size() != 6U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n'
              << "expected: " << expected << '\n'
              << "actual:   " << actual << '\n';
    return 2;
  }
  return 0;
}
