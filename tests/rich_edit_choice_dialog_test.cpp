#include "support/rich_edit_choice_dialog_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using rich_edit_choice_dialog_test_support::hex32;

std::string expected_output(
    const rich_edit_choice_dialog_test_support::Vector& v) {
  std::string events;
  events += "e:" + hex32(v.receiver) + ":" + hex32(v.window) + ":" +
      hex32(v.message) + ":" + hex32(v.wparam) + ":" + hex32(v.lparam) +
      ":" + hex32(v.nested_result) + ";";
  std::uint32_t result = 1U;
  if (v.nested_result == 0U) {
    if (v.message == 0x2bU) {
      events += "d:" + hex32(v.lparam) + ":00000001:00000000;";
    } else if (v.message == 0x405U) {
      if (static_cast<std::int32_t>(v.lparam) < 200) {
        events += "i:004b0770:" +
            hex32(v.first_selection & 0xffU) + ":" +
            hex32(v.second_selection & 0xffU) + ":" +
            hex32(v.third_selection & 0xffU) + ":" +
            hex32(v.insert_result) + ";";
      }
      events += "x:" + hex32(v.window) + ":" + hex32(v.lparam) + ":" +
          hex32(v.end_result) + ";";
    }
    events += "o:" + hex32(v.receiver) + ":" + hex32(v.message) + ":" +
        hex32(v.wparam) + ":" + hex32(v.lparam) + ":" +
        hex32(v.outer_result) + ";";
    result = v.outer_result;
  }
  return "name=" + v.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace rich_edit_choice_dialog_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_choice_dialog.tsv");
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
