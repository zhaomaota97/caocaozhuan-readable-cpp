#include "support/unit_detail_dialog_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using unit_detail_dialog_test_support::hex32;

std::string expected_output(
    const unit_detail_dialog_test_support::Vector& vector) {
  const auto selection_x = vector.band < 2U
      ? static_cast<std::uint8_t>(vector.selection_x) : std::uint8_t{0xff};
  const auto selection_y = vector.band < 2U
      ? static_cast<std::uint8_t>(vector.selection_y) : std::uint8_t{0xff};
  const std::uint8_t state[8] = {
      static_cast<std::uint8_t>(vector.class_index), 200, selection_x,
      selection_y, 1, 0, 0, 0};
  std::string state_hex;
  const char* digits = "0123456789abcdef";
  for (const auto byte : state) {
    state_hex += digits[byte >> 4U];
    state_hex += digits[byte & 0x0fU];
  }
  const auto events = "band:entry=" + hex32(vector.class_index) + ";open:object=" +
      hex32(vector.receiver) + ":resource=00000149:parent=" +
      hex32(vector.parent) + ";";
  return "name=" + vector.name + " state=" + state_hex + " events=" + events;
}

}  // namespace

int main() {
  using namespace unit_detail_dialog_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_detail_dialog.tsv");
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
