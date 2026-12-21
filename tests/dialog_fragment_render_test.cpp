#include "support/dialog_fragment_render_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using dialog_fragment_render_test_support::hex32;

std::string expected_output(
    const dialog_fragment_render_test_support::Vector& vector) {
  std::string events = "surface=00000014;retain;fill:x=00000071:y=0000001b:width=" +
      hex32(static_cast<std::uint32_t>(vector.width - 0x94)) +
      ":height=00000040:mode=00000000:color=00000012;color=0000001f;";
  std::size_t offset = 0;
  auto y = 0x1f;
  while (vector.text[offset] != 0U && y < 0x5b) {
    events += "render:x=0000000e:y=" + hex32(static_cast<std::uint32_t>(y)) +
        ":offset=" + hex32(static_cast<std::uint32_t>(offset)) +
        ":interactive=00000000;";
    offset += static_cast<std::size_t>(dialog_fragment_render_test_support::
        fragment_length(vector.text.data() + offset));
    y += 0x14;
  }
  events += "release;surface=00000000;";
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main() {
  using namespace dialog_fragment_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_fragment_render.tsv");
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
