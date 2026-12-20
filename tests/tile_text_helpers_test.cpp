#include "support/tile_text_helpers_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using tile_text_helpers_test_support::hex32;
using tile_text_helpers_test_support::hex8;
using tile_text_helpers_test_support::Vector;

std::string expected_output(const Vector& vector) {
  std::uint32_t result = 0;
  std::string events;
  switch (vector.operation) {
    case 0x0040F501U: {
      const auto mode = vector.arguments[4];
      events = "configure:first=" + hex32((mode & 0xFF00U) >> 8U) +
          ":second=" + hex32(mode & 0xFFU) + ":third=00000000;" +
          "draw:first=" + hex32(vector.arguments[0] << 3U) +
          ":second=" + hex32(vector.arguments[1]) +
          ":third=" + hex32(vector.arguments[2] << 3U) +
          ":fourth=" + hex32(vector.arguments[3]) +
          ":fifth=" + hex32(vector.arguments[5]) + ";";
      result = vector.result;
      break;
    }
    case 0x0040F9CFU:
      for (const auto byte : vector.text) {
        events += "walk:object=" + hex32(vector.receiver) +
            ":first=" + hex8(byte) + ":second=00000000;";
        if (byte == vector.stop_char) {
          result = vector.result;
          break;
        }
      }
      break;
    case 0x0040FA1AU:
      events = "begin;append:object=" + hex32(vector.receiver) +
          ":text=" + hex32(vector.arguments[0]) + ";end;order=010203;";
      result = vector.end_result;
      break;
    case 0x0040FA39U: {
      const auto length = static_cast<std::uint32_t>(vector.text.size());
      const auto width = vector.arguments[0];
      const auto padding = width > length ? (width - length) >> 1U : 0U;
      std::uint32_t cursor_x = vector.arguments[1] + padding;
      const auto line_width =
          vector.arguments[3] - vector.arguments[2] + 1U;
      while (cursor_x >= line_width) cursor_x -= line_width;
      cursor_x += vector.arguments[2];
      events = std::string("begin;append:object=00000001:text=00000001;") +
          "end;order=010203;cursor=" + hex32(cursor_x);
      result = 0;
      break;
    }
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace tile_text_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/tile_text_helpers.tsv");
  if (vectors.size() != 18U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    const auto actual = run(vector);
    if (actual != expected) {
      std::cerr << "case=" << vector.name << '\n'
                << "actual:   " << actual << '\n'
                << "expected: " << expected << '\n';
      return 12;
    }
  }
  return 0;
}
