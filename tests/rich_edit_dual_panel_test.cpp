#include "support/rich_edit_dual_panel_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using rich_edit_dual_panel_test_support::hex32;

std::string expected_output(
    const rich_edit_dual_panel_test_support::Vector& vector) {
  const auto receiver = hex32(vector.receiver);
  std::string events;
  events += "center:window=" + hex32(vector.window) +
      ":anchor=" + hex32(vector.anchor) + ";";
  events += "control:id=00000402:window=" + hex32(vector.first_control) + ";";
  events += "editor:index=00000001:object=" + receiver +
      ":window=" + hex32(vector.window) + ":message=00000110:wparam=" +
      hex32(vector.first_control) + ":lparam=00000402;";
  events += "control:id=00000403:window=" + hex32(vector.second_control) + ";";
  events += "editor:index=00000002:object=" + receiver +
      ":window=" + hex32(vector.window) + ":message=00000110:wparam=" +
      hex32(vector.second_control) + ":lparam=00000403;";
  events += "control:id=00000405:window=" + hex32(vector.list_control) + ";";
  events += "tracker:object=" + receiver +
      ":window=" + hex32(vector.list_control) + ";";
  for (std::uint32_t index = 0; index < 2U; ++index) {
    events += "format:index=" + hex32(index) + ";";
    events += "send:window=" + hex32(vector.list_control) +
        ":message=00001307:wparam=" + hex32(index) +
        ":size=00000001:text=label-" + std::to_string(index) + ";";
  }
  events += "send:window=" + hex32(vector.list_control) +
      ":message=0000130c:wparam=00000000;";
  events += "switch:object=" + receiver + ":mode=00000000;";
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main() {
  using namespace rich_edit_dual_panel_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_dual_panel.tsv");
  if (vectors.size() != 6U) return 10;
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
