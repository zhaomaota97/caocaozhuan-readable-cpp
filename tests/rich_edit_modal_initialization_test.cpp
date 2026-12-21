#include "support/rich_edit_modal_initialization_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using rich_edit_modal_initialization_test_support::hex32;

std::string expected_output(
    const rich_edit_modal_initialization_test_support::Vector& v) {
  std::string e;
  e += "f:" + hex32(v.level) + ";";
  e += "d:" + hex32(v.window) + ":00000475:" + hex32(v.level) +
      ":00000000:" + hex32(v.setdlg_result) + ";";
  e += "g:" + hex32(v.window) + ":0000056e:" + hex32(v.list_control) + ";";
  e += "t:" + hex32(v.receiver) + ":" + hex32(v.list_control) + ";";
  e += "g:" + hex32(v.window) + ":000005b1:" + hex32(v.shown_control) + ";";
  e += "g:" + hex32(v.window) + ":000003eb:" + hex32(v.hidden_control) + ";";
  e += "l:" + hex32(v.list_control) + ":00486c78:" + hex32(v.shown_control) +
      "," + hex32(v.hidden_control) + ";";
  e += "m:" + hex32(v.list_control) + ":0000130c:00000000:00000000:" +
      hex32(v.send_result) + ";";
  e += "e:" + hex32(v.list_control) + ":00000000:" +
      hex32(v.enable_result) + ";";
  e += "g:" + hex32(v.window) + ":000003eb:" + hex32(v.hidden_control) + ";";
  e += "h:" + hex32(v.hidden_control) + ":00000000:" +
      hex32(v.show_result) + ";";
  e += "g:" + hex32(v.window) + ":000005b1:" + hex32(v.shown_control) + ";";
  e += "h:" + hex32(v.shown_control) + ":00000005:" +
      hex32(v.show_result) + ";";
  e += "g:" + hex32(v.window) + ":000005b1:" + hex32(v.shown_control) + ";";
  e += "v:" + hex32(v.receiver) + ":" + hex32(v.window) +
      ":00000110:" + hex32(v.shown_control) + ":000005b1:" +
      hex32(v.nested_result) + ";";
  e += "i:" + hex32(v.receiver) + ":00000000:" + hex32(v.receiver) + ":" +
      hex32(v.insert_result) + ";";
  e += "g:" + hex32(v.window) + ":00000002:" + hex32(v.action_control) + ";";
  e += "e:" + hex32(v.action_control) + ":00000000:" +
      hex32(v.enable_result) + ";";
  e += "s:" + hex32(v.window) + ":00000000:" + hex32(v.menu) + ";";
  e += "n:" + hex32(v.menu) + ":0000f060:00000001:" +
      hex32(v.menu_result) + ";";
  e += "p:" + hex32(v.window) + ":" + hex32(v.parent) + ";";
  e += "z:" + hex32(v.window) + ":" + hex32(v.parent) + ";";
  return "name=" + v.name + " events=" + e;
}

}  // namespace

int main() {
  using namespace rich_edit_modal_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_modal_initialization.tsv");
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
